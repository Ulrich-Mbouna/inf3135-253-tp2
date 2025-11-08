setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  root_dir="$(cd "$( dirname "$BATS_TEST_FILENAME" )/.." >/dev/null 2>&1 && pwd)"
  PATH="$root_dir/bin:$PATH"
  examples_dir="$root_dir/examples"
}

@test "tempo interpolate with 3 observations returns 11 values" {
  run tempo interpolate < "$examples_dir/3_10s.ts"
  assert_line --index 0 "2025-09-01T09:00:00 10"
  assert_line --index 1 "2025-09-01T09:00:01 12"
  assert_line --index 2 "2025-09-01T09:00:02 14"
  assert_line --index 3 "2025-09-01T09:00:03 16"
  assert_line --index 4 "2025-09-01T09:00:04 18"
  assert_line --index 5 "2025-09-01T09:00:05 20"
  assert_line --index 6 "2025-09-01T09:00:06 19"
  assert_line --index 7 "2025-09-01T09:00:07 18"
  assert_line --index 8 "2025-09-01T09:00:08 17"
  assert_line --index 9 "2025-09-01T09:00:09 16"
  assert_line --index 10 "2025-09-01T09:00:10 15"

  [ "$status" -eq 0 ]

}
