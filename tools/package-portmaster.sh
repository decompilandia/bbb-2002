#!/bin/sh
# Monta o pacote PortMaster: "BBB 2002.sh" + pasta bbb2002/ (Frente 12).
# Uso: sh tools/package-portmaster.sh [saida.tar.gz]
set -eu

repo_root=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
output=${1:-"$repo_root/bbb-2002-portmaster.tar.gz"}

# Hashes dos DATs originais (mesmas constantes de src/portmaster.h).
BBB_SHA=76f3d92dd2739cee5fb509965ffc2cc628ac9bc967ae9957d00f8b11e28d95d9
SOUND_SHA=0d2b60f0842c97586dae964a097332df687d29a6dd627e7737af303a2bb49bb8
MUSIC_SHA=dd7083699c84c7f24236e1796a78accda70b8d83a256556676635c381fceb5ef

check_sha() {
    file=$1
    expected=$2
    [ -f "$file" ] || { echo "ERRO: $file ausente" >&2; exit 1; }
    actual=$(sha256sum "$file" | awk '{print $1}')
    if [ "$actual" != "$expected" ]; then
        echo "ERRO: $file nao confere com o original" >&2
        exit 1
    fi
}

check_sha "$repo_root/extracted/BBB.DAT" "$BBB_SHA"
check_sha "$repo_root/extracted/BBBSOUND.DAT" "$SOUND_SHA"
check_sha "$repo_root/extracted/BBBMUSIC.DAT" "$MUSIC_SHA"

if [ ! -x "$repo_root/bbb" ]; then
    (cd "$repo_root" && make)
fi

staging=$(mktemp -d)
trap 'rm -rf "$staging"' EXIT HUP INT TERM
package="$staging/root"
mkdir -p "$package/bbb2002/extracted"

cp "$repo_root/bbb" "$package/bbb2002/bbb2002"
chmod +x "$package/bbb2002/bbb2002"
cp "$repo_root/bbb2002.sh" "$package/bbb2002/bbb2002.sh"
chmod +x "$package/bbb2002/bbb2002.sh"
cp "$repo_root/bbb2002.gptk" "$package/bbb2002/bbb2002.gptk"
cp "$repo_root/extracted/BBB.DAT" "$repo_root/extracted/BBBSOUND.DAT" \
   "$repo_root/extracted/BBBMUSIC.DAT" "$package/bbb2002/extracted/"
cp "$repo_root/COMO-JOGAR.md" "$package/bbb2002/COMO-JOGAR.md"

cat > "$package/BBB 2002.sh" <<'EOF'
#!/bin/bash
# Entrada PortMaster: /roms/ports/BBB 2002.sh -> /roms/ports/bbb2002/bbb2002.sh
HERE="$(cd "$(dirname "$0")" && pwd)"
exec "$HERE/bbb2002/bbb2002.sh" "$@"
EOF
chmod +x "$package/BBB 2002.sh"

(cd "$package" && sha256sum "BBB 2002.sh" bbb2002/bbb2002 bbb2002/bbb2002.sh \
    bbb2002/bbb2002.gptk bbb2002/extracted/BBB.DAT \
    bbb2002/extracted/BBBSOUND.DAT bbb2002/extracted/BBBMUSIC.DAT > SHA256SUMS)

tar -czf "$staging/bbb-2002-portmaster.tar.gz" -C "$package" \
    "BBB 2002.sh" bbb2002 SHA256SUMS
cp "$staging/bbb-2002-portmaster.tar.gz" "$output"
printf 'Pacote PortMaster criado: %s\n' "$output"
