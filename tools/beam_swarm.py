#!/usr/bin/env python3
"""Thin Beam swarm: direct OpenCode Go API, 3 tools, no Hermes."""
import json, subprocess, sys, urllib.request, urllib.error, uuid, os, threading, time
sys.path.insert(0, "/opt/muse/skills/custom-connector-setup/bin")
from dynamic_credentials import add_surrogate_to_request, read_json_response

BASE = "https://opencode.ai/inference/go"
ROOT = os.path.expanduser("~/workspace/bbb-2002")
MODEL = "beam-contributor"

TOOLS = [
 {"type":"function","function":{"name":"exec","description":"Run bash in repo root. Output truncated to 6000 chars.",
  "parameters":{"type":"object","properties":{"cmd":{"type":"string"}},"required":["cmd"]}}},
 {"type":"function","function":{"name":"write_file","description":"Write file relative to repo root.",
  "parameters":{"type":"object","properties":{"path":{"type":"string"},"content":{"type":"string"}},"required":["path","content"]}}},
 {"type":"function","function":{"name":"read_file","description":"Read file relative to repo root (first 8000 chars).",
  "parameters":{"type":"object","properties":{"path":{"type":"string"}},"required":["path"]}}},
]

PROVIDERS=[("https://opencode.ai/inference/go","custom.opencode-go","opencode.ai","beam-contributor"),
           ("https://www.freeai.com/api","custom.freeai","www.freeai.com","cheaperinference/beam-contributor")]
def call(payload, prov=0):
    base,conn,host,model = PROVIDERS[0] if prov%4==0 else PROVIDERS[1]
    payload=dict(payload); payload["model"]=model
    data = json.dumps(payload).encode()
    req = urllib.request.Request(base+"/v1/chat/completions", data=data, method="POST")
    req.add_header("User-Agent","opencode/1.0 (linux; x86_64)")
    req.add_header("Accept","application/json")
    req.add_header("x-opencode-session", str(uuid.uuid4()))
    req.add_header("Content-Type","application/json")
    add_surrogate_to_request(req, conn, allowed_hosts=[host])
    with urllib.request.urlopen(req, timeout=180) as r:
        return read_json_response(r)

def run_tool(name, args):
    try:
        if name=="exec":
            p=subprocess.run(["bash","-lc",args["cmd"]],cwd=ROOT,capture_output=True,text=True,timeout=120)
            return (p.stdout+p.stderr)[-3000:] or f"(exit {p.returncode}, no output)"
        if name=="write_file":
            path=os.path.join(ROOT,args["path"]); os.makedirs(os.path.dirname(path),exist_ok=True)
            open(path,"w").write(args["content"]); return f"wrote {len(args['content'])} bytes to {args['path']}"
        if name=="read_file":
            return open(os.path.join(ROOT,args["path"])).read()[:8000]
    except Exception as e:
        return f"ERROR: {e}"
    return "unknown tool"

def agent(task_id, brief, outpath=None, prov=0):
    t0=time.time()
    msgs=[{"role":"system","content":"You are a focused reverse-engineering worker in repo ~/workspace/bbb-2002 (BBB 2002 decomp). Be terse. Use tools. WRITE your output file early, then refine. Never commit. Finish with a short report."},
          {"role":"user","content":brief}]
    for step in range(14):
        try:
            payload={"model":MODEL,"messages":msgs,"max_tokens":8192}
            if step<7: payload["tools"]=TOOLS
            res=call(payload,prov)
        except Exception as e:
            print(f"[{task_id}] API error step {step}: {e}",flush=True); time.sleep(min(60,10*(step+1))); continue
        m=res["choices"][0]["message"]; msgs.append(m)
        tcs=m.get("tool_calls") or []
        if not tcs:
            txt=m.get('content') or ''
            if outpath and len(txt)>200:
                p=os.path.join(ROOT,outpath); os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w').write(txt)
            print(f"[{task_id}] done in {time.time()-t0:.0f}s steps={step+1} report={len(txt)} chars",flush=True)
            return
        for tc in tcs:
            fn=tc["function"]; args=json.loads(fn["arguments"] or "{}")
            out=run_tool(fn["name"],args)
            print(f"[{task_id}] {fn['name']} {str(args)[:80]} -> {len(out)} chars",flush=True)
            msgs.append({"role":"tool","tool_call_id":tc["id"],"content":out})
        if step==6: msgs.append({"role":"user","content":"STOP exploring. Reply NOW with the complete markdown report as your final message."})
    print(f"[{task_id}] STEP LIMIT",flush=True)

if __name__=="__main__":
    tasks=json.load(open(sys.argv[1]))
    threads=[threading.Thread(target=agent,args=(t["id"],t["brief"],t.get("out"),i)) for i,t in enumerate(tasks)]
    [t.start() for t in threads]; [t.join() for t in threads]
    print("SWARM DONE")
