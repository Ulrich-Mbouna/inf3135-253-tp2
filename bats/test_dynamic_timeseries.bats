setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  root_dir="$(cd "$( dirname "$BATS_TEST_FILENAME" )/.." >/dev/null 2>&1 && pwd)"
  PATH="$root_dir/bin:$PATH"
  examples_dir="$root_dir/examples"
}

# Show subcommand
@test "tempo show with default capacity observations returns no errors" {
  run tempo show < "$examples_dir/limit_capacity.ts"
  assert_line --index 0 "2025-09-01T09:00:00 10"
  assert_line --index 1 "2025-09-01T10:00:00 12"
  assert_line --index 2 "2025-09-01T11:00:00 15"

  [ "$status"  -eq 0 ]
}

@test "tempo show with more than default capacity observations returns no errors" {
  run tempo show < "$examples_dir/exceed_capacity.ts"
  assert_line --index 0 "2025-09-01T00:00:00 12"
  assert_line --index 1 "2025-09-01T01:00:00 18"
  assert_line --index 2 "2025-09-01T02:00:00 25"
  assert_line --index 3 "2025-09-01T03:00:00 22"
  assert_line --index 4 "2025-09-01T04:00:00 30"
  assert_line --index 5 "2025-09-01T05:00:00 28"
  assert_line --index 6 "2025-09-01T06:00:00 35"
  assert_line --index 7 "2025-09-01T07:00:00 40"
  assert_line --index 8 "2025-09-01T08:00:00 38"
  assert_line --index 9 "2025-09-01T09:00:00 45"
  assert_line --index 10 "2025-09-01T10:00:00 50"
  assert_line --index 11 "2025-09-01T11:00:00 42"

  [ "$status"  -eq 0 ]
}

@test "tempo show with 20 capacity observations returns no errors" {
  run tempo show < "$examples_dir/exceed_capacity_20.ts"
  assert_line --index 0 "2025-09-01T09:00:00 10"
  assert_line --index 1 "2025-09-01T10:00:00 12"
  assert_line --index 2 "2025-09-01T11:00:00 14"
  assert_line --index 3 "2025-09-01T12:00:00 16"
  assert_line --index 4 "2025-09-01T13:00:00 18"
  assert_line --index 5 "2025-09-01T14:00:00 20"
  assert_line --index 6 "2025-09-01T15:00:00 22"
  assert_line --index 7 "2025-09-01T16:00:00 24"
  assert_line --index 8 "2025-09-01T17:00:00 26"
  assert_line --index 9 "2025-09-01T18:00:00 28"
  assert_line --index 10 "2025-09-01T19:00:00 30"

  [ "$status"  -eq 0 ]
}

# Describe subcommand
@test "tempo describe with default capacity observations returns no errors" {
  run tempo describe < "$examples_dir/limit_capacity.ts"
  assert_line --index 0 "Domain: [2025-09-01T09:00:00, 2025-09-01T18:00:00]"
  assert_line --index 1 "Codomain: [10, 57]"
  assert_line --index 2 "Size: 10"
  assert_line --index 3 "Duration: 32400"
  assert_line --index 4 "Amplitude: 47"

  [ "$status"  -eq 0 ]
}

@test "tempo describe with more than default capacity observations returns no errors" {
  run tempo describe < "$examples_dir/exceed_capacity.ts"
  assert_line --index 0 "Domain: [2025-09-01T00:00:00, 2025-09-01T11:00:00]"
  assert_line --index 1 "Codomain: [12, 50]"
  assert_line --index 2 "Size: 12"
  assert_line --index 3 "Duration: 39600"
  assert_line --index 4 "Amplitude: 38"

  [ "$status"  -eq 0 ]
}

@test "tempo describe with 20 capacity observations returns no errors" {
  run tempo describe < "$examples_dir/exceed_capacity_20.ts"
  assert_line --index 0 "Domain: [2025-09-01T09:00:00, 2025-09-02T04:00:00]"
  assert_line --index 1 "Codomain: [10, 48]"
  assert_line --index 2 "Size: 20"
  assert_line --index 3 "Duration: 68400"
  assert_line --index 4 "Amplitude: 38"

  [ "$status"  -eq 0 ]
}

@test "tempo show with many capacity observations returns with errors" {
  run tempo show < "$examples_dir/exceed_capacity_20_test.ts"
  assert_line --index 0 "2025-09-01T09:00:00 10"
  assert_line --index 1 "2025-09-01T10:00:00 12"
  assert_line --index 2 "2025-09-01T11:00:00 14"
  assert_line --index 3 "2025-09-01T12:00:00 16"
  assert_line --index 4 "2025-09-01T13:00:00 18"
  assert_line --index 5 "2025-09-01T14:00:00 20"
  assert_line --index 6 "2025-09-01T15:00:00 22"
  assert_line --index 7 "2025-09-01T16:00:00 24"

  [ "$status"  -eq 0 ]
}