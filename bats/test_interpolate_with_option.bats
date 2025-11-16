setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  root_dir="$(cd "$(dirname "$BATS_TEST_FILENAME")/.." >/dev/null 2>&1 && pwd)"
  PATH="$root_dir/bin:$PATH"
  examples_dir="$root_dir/examples"
}

# Option -s
@test "test interpolate with option -s 2s works" {
  run tempo interpolate -s 2s < "$examples_dir/3_10s.ts"
  assert_line --index 0 "2025-09-01T09:00:00 10"
  assert_line --index 1 "2025-09-01T09:00:02 14"
  assert_line --index 2 "2025-09-01T09:00:04 18"
  assert_line --index 3 "2025-09-01T09:00:06 19"
  assert_line --index 4 "2025-09-01T09:00:08 17"
  assert_line --index 5 "2025-09-01T09:00:10 15"
}

@test "test interpolate with larger time step returns reference observation" {
  run tempo interpolate -s 10h < "$examples_dir/3_10s.ts"
  assert_line --index 0 "2025-09-01T09:00:00 10"
}

@test "test interpolate with invalid time step exits with error" {
  run tempo interpolate -s 3x <"$examples_dir/3_10s.ts"
  assert_failure
  assert_output --partial "error: unrecognized option value '3x' for -s/--step"
}

@test "test interpolate with zero time step exits with error" {
  run tempo interpolate -s 0s <"$examples_dir/3_10s.ts"
  assert_failure
  assert_output --partial "error: unrecognized option value '0s' for -s/--step"
}
@test "test interpolate with negative time step exits with error" {
  run tempo interpolate -s -5s <"$examples_dir/3_10s.ts"
  assert_failure
  assert_output --partial "error: unrecognized option value '-5s' for -s/--step"
}

@test "test interpolate with option -s 1m works" {
  run tempo interpolate -s 1m <"$examples_dir/3_10s.ts"
  assert_line --index 0 "2025-09-01T09:00:00 10"
}

@test "test interpolate with option --step 1m works" {
  run tempo interpolate --step 1m <"$examples_dir/3_10s.ts"
  assert_line --index 0 "2025-09-01T09:00:00 10"
}

@test "test interpolate with option -s 10s works" {
  run tempo interpolate -s 10s <"$examples_dir/3_10s.ts"
  assert_line --index 0 "2025-09-01T09:00:00 10"
  assert_line --index 1 "2025-09-01T09:00:10 15"
}

@test "test interpolate without option uses default step 1s" {
  run tempo interpolate <"$examples_dir/3_10s.ts"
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

@test "test interpolate with bad option exits with error" {
  run tempo interpolate --stepp 2s <"$examples_dir/3_10s.ts"
  assert_failure
  assert_output --partial "error: unrecognized subcommand option '--stepp'"
}

@test "test interpolate without integer in time step -s s exits with error" {
  run tempo interpolate -s s <"$examples_dir/3_10s.ts"
  assert_failure
  assert_output --partial "error: unrecognized option value 's' for -s/--step"
}

@test "test interpolate without unit in time step -s 10 exits with error" {
  run tempo interpolate -s 10 <"$examples_dir/3_10s.ts"
  assert_failure
  assert_output --partial "error: unrecognized option value '10' for -s/--step"
}

# Option --step
@test "test interpolate with option --step 2s works" {
  run tempo interpolate --step 2s <"$examples_dir/3_10s.ts"
  assert_line --index 0 "2025-09-01T09:00:00 10"
  assert_line --index 1 "2025-09-01T09:00:02 14"
  assert_line --index 2 "2025-09-01T09:00:04 18"
  assert_line --index 3 "2025-09-01T09:00:06 19"
  assert_line --index 4 "2025-09-01T09:00:08 17"
  assert_line --index 5 "2025-09-01T09:00:10 15"
}
