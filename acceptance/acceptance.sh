#!/usr/bin/env bash
set -u
set -o pipefail
export LC_ALL=C

cd "$(dirname "$0")/.." || exit 1

WORK=$(mktemp -d "$PWD/acceptance/run.XXXXXX") || exit 1
trap 'rm -rf -- "$WORK"' EXIT

LOG="$PWD/acceptance/acceptance.log"

passed=0
failed=0
skipped=0

chmod 700 "$WORK"

printf '%s\n' 'user:P@ssW0rd' > "$WORK/good.conf"
printf '%s\n' 'user:wrongpassword' > "$WORK/badpass.conf"
printf '%s\n' 'unknown:P@ssW0rd' > "$WORK/unknown.conf"
printf '%s\n' 'user' > "$WORK/invalid.conf"

cat > "$WORK/input.txt" <<'EOF'
4
3 1 2 3
4 10 20 30 40
1 65535
3 0 0 0
EOF

printf '1\n1 65536\n' > "$WORK/overflow.txt"
touch "$WORK/empty.txt"
printf '4 6 100 65535 0\n' > "$WORK/expected.txt"

chmod 600 "$WORK/"*.conf

common=(
    -a 127.0.0.1
    -p 33333
    -i "$WORK/input.txt"
    -o "$WORK/result.txt"
    -c "$WORK/good.conf"
)

run() {
    local id="$1"
    local title="$2"
    local expected_rc="$3"
    local expected_text="$4"
    shift 4

    printf '\n=== %s %s ===\n' "$id" "$title"
    printf 'Command: '
    printf '%q ' "$@"
    printf '\n'

    printf 'Expected exit code: %s\n' "$expected_rc"
    printf 'Expected text: %s\n' "$expected_text"

    timeout 40s "$@" > "$WORK/output.log" 2>&1
    local rc=$?

    cat "$WORK/output.log"
    printf 'Actual exit code: %s\n' "$rc"

    local ok=1

    if [[ "$rc" != "$expected_rc" ]]; then
        ok=0
    fi

    if [[ -n "$expected_text" ]] &&
       ! grep -Fq -- "$expected_text" "$WORK/output.log"; then
        ok=0
    fi

    if [[ "$id" == "FT-14" ]]; then
        echo "Expected file:"
        cat "$WORK/expected.txt"

        echo "Actual file:"
        cat "$WORK/result.txt" 2>/dev/null || true

        if ! cmp -s "$WORK/expected.txt" "$WORK/result.txt"; then
            ok=0
        fi
    fi

    if [[ "$ok" == 1 ]]; then
        echo "RESULT: $id PASS"
        ((passed+=1))
    else
        echo "RESULT: $id FAIL"
        ((failed+=1))
    fi
}

suite() {
    echo "======================================"
    echo "ACCEPTANCE TESTING - VARIANT 25"
    echo "uint16_t / SHA224 / client-side salt"
    echo "======================================"
    date -Iseconds
    echo "Commit: $(git rev-parse --short HEAD)"
    echo "Server: 127.0.0.1:33333"

    echo
    echo "Valid input:"
    cat "$WORK/input.txt"

    run FT-01 "No arguments" 0 "Usage:" \
        ./client

    run FT-02 "Help" 0 "Usage:" \
        ./client --help

    run FT-03 "Missing required option" 1 "Interface error" \
        ./client -a 127.0.0.1 -o "$WORK/result.txt"

    run FT-04 "Unknown option" 1 "Interface error" \
        ./client --unknown

    run FT-05 "Invalid port" 1 "Interface error" \
        ./client -a 127.0.0.1 -p 0 \
        -i "$WORK/input.txt" -o "$WORK/result.txt" \
        -c "$WORK/good.conf"

    run FT-06 "Missing input file" 1 "I/O error" \
        ./client -a 127.0.0.1 \
        -i "$WORK/absent.txt" -o "$WORK/result.txt" \
        -c "$WORK/good.conf"

    run FT-07 "Empty input file" 1 "I/O error" \
        ./client -a 127.0.0.1 \
        -i "$WORK/empty.txt" -o "$WORK/result.txt" \
        -c "$WORK/good.conf"

    run FT-08 "Value outside uint16_t range" 1 "0..65535" \
        ./client -a 127.0.0.1 \
        -i "$WORK/overflow.txt" -o "$WORK/result.txt" \
        -c "$WORK/good.conf"

    run FT-09 "Invalid credentials format" 1 "I/O error" \
        ./client -a 127.0.0.1 \
        -i "$WORK/input.txt" -o "$WORK/result.txt" \
        -c "$WORK/invalid.conf"

    run FT-10 "Invalid IPv4 address" 1 "Network error" \
        ./client -a 300.1.1.1 \
        -i "$WORK/input.txt" -o "$WORK/result.txt" \
        -c "$WORK/good.conf"

    if command -v ss >/dev/null &&
       [[ -z "$(ss -H -ltn 'sport = :33334')" ]]; then

        run FT-11 "Server unavailable" 1 "Network error" \
            ./client -a 127.0.0.1 -p 33334 \
            -i "$WORK/input.txt" -o "$WORK/result.txt" \
            -c "$WORK/good.conf"
    else
        echo "RESULT: FT-11 SKIP (port not verified free)"
        ((skipped+=1))
    fi

    run FT-12 "Wrong password" 1 "Authentication error" \
        ./client -a 127.0.0.1 \
        -i "$WORK/input.txt" -o "$WORK/result.txt" \
        -c "$WORK/badpass.conf"

    run FT-13 "Unknown user" 1 "Authentication error" \
        ./client -a 127.0.0.1 \
        -i "$WORK/input.txt" -o "$WORK/result.txt" \
        -c "$WORK/unknown.conf"

    rm -f "$WORK/result.txt"

    run FT-14 "Successful calculation" 0 "" \
        ./client "${common[@]}"

    run FT-15 "Cannot create output file" 1 "I/O error" \
        ./client -a 127.0.0.1 \
        -i "$WORK/input.txt" \
        -o "$WORK/nonexistent/result.txt" \
        -c "$WORK/good.conf"

    echo
    echo "======================================"
    echo "ACCEPTANCE TEST SUMMARY"
    echo "TOTAL:   $((passed+failed+skipped))"
    echo "PASSED:  $passed"
    echo "FAILED:  $failed"
    echo "SKIPPED: $skipped"
    echo "======================================"

    [[ "$failed" == 0 && "$skipped" == 0 ]]
}

suite | tee "$LOG"
