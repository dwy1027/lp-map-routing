#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
bin="$root/lp-map-routing"
tmpdir="$(mktemp -d)"
trap 'rm -rf "$tmpdir"' EXIT

fail() {
  echo "FAIL: $*" >&2
  exit 1
}

expect_eq() {
  local got="$1"
  local want="$2"
  local label="$3"
  if [[ "$got" != "$want" ]]; then
    fail "$label"$'\n'"expected:"$'\n'"$want"$'\n'"got:"$'\n'"$got"
  fi
}

# Original four-node graph: shortest path 0 -> 2 -> 1 -> 3, distance 3.
out="$("$bin" "$root/maps/four-nodes.txt" 0 3)"
expect_eq "$out" $'Path: 0 2 1 3\nDistance: 3' "four-node shortest path"

# Same node: zero-length path.
out="$("$bin" "$root/maps/four-nodes.txt" 2 2)"
expect_eq "$out" $'Path: 2\nDistance: 0' "start equals goal"

# Named map from the README.
out="$("$bin" "$root/maps/places.txt" Campus Park)"
expect_eq "$out" $'Path: Campus Station Library Museum Park\nDistance: 9' "named map path"

# Unreachable goal.
cat > "$tmpdir/disconnected.txt" <<'EOF'
A B 1
C D 1
EOF
out="$("$bin" "$tmpdir/disconnected.txt" A D)"
expect_eq "$out" "No path from A to D" "unreachable goal"

# Missing file.
if "$bin" "$tmpdir/missing.txt" A B >/dev/null 2>"$tmpdir/err.txt"; then
  fail "missing map file should fail"
fi
grep -q "cannot open map file" "$tmpdir/err.txt" || fail "missing file error text"

# Negative weight is rejected.
cat > "$tmpdir/negative.txt" <<'EOF'
A B -1
EOF
if "$bin" "$tmpdir/negative.txt" A B >/dev/null 2>"$tmpdir/err.txt"; then
  fail "negative weight should fail"
fi
grep -q "negative weight" "$tmpdir/err.txt" || fail "negative weight error text"

# Unknown node is rejected.
if "$bin" "$root/maps/four-nodes.txt" 0 9 >/dev/null 2>"$tmpdir/err.txt"; then
  fail "unknown goal should fail"
fi
grep -q "unknown goal node" "$tmpdir/err.txt" || fail "unknown node error text"

echo "All tests passed."
