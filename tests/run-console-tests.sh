#!/usr/bin/env bash
# Plays each recorded session in tests/console/*.input.txt into the console version and compares the
# output with *.expected.txt.
# Sessions 1-4 were first recorded with the original Java version, so the C++ port was checked to
# behave exactly like it. They were updated only where later features changed the screens (the
# split payment and wallet top-up options). Session 5 covers those new features.
#
# Usage:  tests/run-console-tests.sh [path/to/quickbite]      (default: build/bin/quickbite)
set -u
cd "$(dirname "$0")/.."
app="${1:-build/bin/quickbite}"
if [ ! -x "$app" ]; then
    echo "Console app not found at '$app'. Build it first, or pass its path." >&2
    exit 2
fi

normalize() {
    # Windows line endings, and notification times like "14:05" that change every run.
    tr -d '\r' | sed -E 's/[0-9]{2}:[0-9]{2}  /HH:MM  /'
}

failed=0
for input in tests/console/*.input.txt; do
    name="$(basename "$input" .input.txt)"
    expected="tests/console/$name.expected.txt"
    actual="$("$app" --no-color < "$input" 2>&1 | normalize)"
    if diff <(normalize < "$expected") <(printf '%s\n' "$actual") > /dev/null; then
        echo "PASS  $name"
    else
        echo "FAIL  $name"
        diff <(normalize < "$expected") <(printf '%s\n' "$actual") | head -20
        failed=1
    fi
done
exit $failed
