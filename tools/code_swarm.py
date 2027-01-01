#!/usr/bin/env python3
"""Embed code swarm: Nemotron (NIM) + Beam (freeai), max 8 simultaneous/provider.
Usage: code_swarm.py tasks.json repo_root
tasks: [{"name","outfile","brief","provider":"nemotron"|"beam"}]
Model returns raw code text; harness writes outfile, rejects short, retries
with backoff; persistent provider errors stop that provider only.
"""
import asyncio, json, os, sys, time

sys.path.insert(0, os.path.expanduser("~/workspace/custom-connectors/custom.nvidia-nim/bin"))
sys.path.insert(0, os.path.expanduser("~/workspace/custom-connectors/custom.freeai/bin"))
import nim, freeai  # noqa: E402

MODELS = {"nemotron": "nvidia/nemotron-3-ultra-550b-a55b",
          "beam": "cheaperinference/beam-contributor"}
dead = {p: False for p in MODELS}
stats = {p: {"ok": 0, "fail": 0, "err": 0, "short": 0} for p in MODELS}
consec_err = {p: 0 for p in MODELS}
SYSTEM = ("You write production C99 code. Reply ONLY with the requested file "
          "contents using the exact ===FILE: path=== markers, no markdown "
          "fences, no explanation. Code must compile with gcc -Wall -Wextra "
          "with zero warnings. ASCII only.")

def call(provider, prompt):
    payload = {"model": MODELS[provider],
               "messages": [{"role": "system", "content": SYSTEM},
                            {"role": "user", "content": prompt}],
               "max_tokens": 12000, "temperature": 0.2}
    if provider == "nemotron":
        out = nim.call("/chat/completions", payload, timeout=600)
    else:
        out = freeai.call("/chat/completions", payload)
    return out["choices"][0]["message"].get("content") or ""

async def run_task(task, repo, sems):
    provider = task["provider"]
    async with sems[provider]:
        if dead[provider]:
            stats[provider]["fail"] += 1
            print(f"[{task['name']}] skip: {provider} parado", flush=True)
            return False
        t0 = time.time()
        for attempt in range(4):
            try:
                content = await asyncio.to_thread(call, provider, task["brief"])
                if len(content) > 1200 and "===FILE:" in content:
                    dest = os.path.join(repo, task["outfile"])
                    os.makedirs(os.path.dirname(dest), exist_ok=True)
                    open(dest, "w").write(content)
                    stats[provider]["ok"] += 1
                    consec_err[provider] = 0
                    print(f"[{task['name']}] {provider} ok {time.time()-t0:.0f}s bytes={len(content)} tent={attempt+1}", flush=True)
                    return True
                stats[provider]["short"] += 1
                print(f"[{task['name']}] {provider} curto/sem marcador {len(content)}B retry", flush=True)
            except Exception as e:
                stats[provider]["err"] += 1
                consec_err[provider] += 1
                print(f"[{task['name']}] {provider} erro tent={attempt+1}: {str(e)[:200]}", flush=True)
                if consec_err[provider] >= 6:
                    dead[provider] = True
                    print(f"!! {provider} parado: erros persistentes", flush=True)
                    break
                await asyncio.sleep(min(60, 10 * (2 ** attempt)))
        stats[provider]["fail"] += 1
        return False

async def main():
    tasks = json.load(open(sys.argv[1]))
    repo = os.path.expanduser(sys.argv[2])
    sems = {p: asyncio.Semaphore(8) for p in MODELS}
    t0 = time.time()
    results = await asyncio.gather(*(run_task(t, repo, sems) for t in tasks))
    print(f"RESULT wall={time.time()-t0:.0f}s ok={sum(results)}/{len(tasks)} stats={json.dumps(stats)} dead={dead}")

if __name__ == "__main__":
    asyncio.run(main())
