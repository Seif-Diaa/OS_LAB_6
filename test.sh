#!/bin/bash

# directory containing *-input.txt and *-output.txt (defaults to testcases)
TEST_DIR="${1:-testcases}"
BIN="./lab6"

# build the binary first and stop if compilation fails
make || exit 1

if [ ! -x "$BIN" ]; then
    echo "Error: $BIN binary not found."
    exit 1
fi

if [ ! -d "$TEST_DIR" ]; then
    echo "Error: test directory '$TEST_DIR' not found."
    exit 1
fi

shopt -s nullglob
inputs=("$TEST_DIR"/*-input.txt)

if [ ${#inputs[@]} -eq 0 ]; then
    echo "No *-input.txt files found in '$TEST_DIR'."
    exit 1
fi

passed=0
failed=0

for infile in "${inputs[@]}"; do
    outfile="${infile%-input.txt}-output.txt"
    name=$(basename "$infile" -input.txt)

    if [ ! -f "$outfile" ]; then
        echo "[SKIP] $name (missing $outfile)"
        continue
    fi

    # compare stdout strictly against expected output (same check as grader)
    diff_out=$("$BIN" < "$infile" | diff -u "$outfile" -)
    if [ $? -eq 0 ]; then
        echo "[PASS] $name"
        passed=$((passed + 1))
    else
        echo "[FAIL] $name"
        echo "$diff_out"
        echo "----------------------------------------"
        failed=$((failed + 1))
    fi
done

echo ""
echo "Total: $((passed + failed)) | Passed: $passed | Failed: $failed"

# exit with 0 only if every test passed
[ "$failed" -eq 0 ]