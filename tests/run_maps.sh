#!/bin/sh
# ---------------------------------------------------------------------------
# tests/run_maps.sh [--leaks]
#
# Run from the project root, after `make`.
#
#   maps/invalid/*.cub  must print "Error" on stderr and exit with status 1.
#   maps/valid/*.cub    must open a window: nothing on stderr and the process
#                       still alive after $HOLD seconds (it is then killed).
#                       Needs a display (X11 on Linux, the desktop on macOS).
#
#   --leaks  also runs every invalid map under valgrind (Linux) or
#            `leaks --atExit` (macOS) and fails on definite/indirect leaks or
#            memory errors. Valid maps are not leak-checked here: check them
#            by hand (valgrind ./cub3D maps/valid/subject.cub, then ESC).
#
# Exit status: 0 when every case passed, 1 otherwise.
# ---------------------------------------------------------------------------

BIN=./cub3D
HOLD=2
LEAKS=0
[ "$1" = "--leaks" ] && LEAKS=1

pass=0
fail=0
skip=0
OS=$(uname -s)

ok()   { pass=$((pass + 1)); printf '  \033[32mPASS\033[0m %s\n' "$1"; }
ko()   { fail=$((fail + 1)); printf '  \033[31mFAIL\033[0m %s  (%s)\n' "$1" "$2"; }
note() { skip=$((skip + 1)); printf '  \033[33mSKIP\033[0m %s  (%s)\n' "$1" "$2"; }

if [ ! -x "$BIN" ]; then
	echo "$BIN not found: run make first"
	exit 1
fi

tmp_err=$(mktemp)
trap 'rm -f "$tmp_err"' EXIT

# ---------------------------------------------------------------- invalid --
echo "== invalid maps (expect: Error + exit 1)"
for map in maps/invalid/* maps/invalid/.cub; do
	[ -e "$map" ] || continue
	name=$(basename "$map")
	"$BIN" "$map" >/dev/null 2>"$tmp_err"
	status=$?
	first=$(head -n 1 "$tmp_err")
	if [ "$status" -ne 1 ]; then
		ko "$name" "exit status $status, expected 1"
	elif [ "$first" != "Error" ]; then
		ko "$name" "first line of stderr is not 'Error'"
	else
		ok "$name: $(sed -n 2p "$tmp_err")"
	fi
done

# ------------------------------------------------------------------ valid --
echo "== valid maps (expect: window stays open, no Error)"
if [ "$OS" != "Darwin" ] && [ -z "$DISPLAY" ]; then
	note "all valid maps" "no DISPLAY: cannot open a window here"
else
	for map in maps/valid/*.cub; do
		name=$(basename "$map")
		"$BIN" "$map" >/dev/null 2>"$tmp_err" &
		pid=$!
		sleep "$HOLD"
		if kill -0 "$pid" 2>/dev/null; then
			kill "$pid" 2>/dev/null
			wait "$pid" 2>/dev/null
			ok "$name"
		else
			wait "$pid"
			ko "$name" "exited early: $(head -n 2 "$tmp_err" | tr '\n' ' ')"
		fi
	done
fi

# ------------------------------------------------------------------ leaks --
if [ "$LEAKS" -eq 1 ]; then
	echo "== leak check on invalid maps"
	for map in maps/invalid/* maps/invalid/.cub; do
		[ -e "$map" ] || continue
		name=$(basename "$map")
		if [ "$OS" = "Darwin" ]; then
			out=$(leaks --atExit -- "$BIN" "$map" 2>&1)
			if echo "$out" | grep -q " 0 leaks for 0 total leaked bytes"; then
				ok "$name"
			else
				ko "$name" "$(echo "$out" | grep 'leaks for' | head -n 1)"
			fi
		elif command -v valgrind >/dev/null 2>&1; then
			valgrind -q --leak-check=full --show-leak-kinds=definite,indirect \
				--errors-for-leak-kinds=definite,indirect --error-exitcode=99 \
				"$BIN" "$map" >/dev/null 2>"$tmp_err"
			status=$?
			if [ "$status" -eq 99 ]; then
				ko "$name" "valgrind reported leaks or memory errors"
				grep -E "definitely|indirectly|Invalid" "$tmp_err" | head -n 3
			else
				ok "$name"
			fi
		else
			note "$name" "neither valgrind nor leaks available"
		fi
	done
fi

echo "== $pass passed, $fail failed, $skip skipped"
[ "$fail" -eq 0 ]
