setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  root_dir="$(cd "$(dirname "$BATS_TEST_FILENAME")/.." >/dev/null 2>&1 && pwd)"
  PATH="$root_dir/bin:$PATH"
  examples_dir="$root_dir/examples"
}
@test "tempo interpolate with timeseries of size 1 works" {
  run tempo interpolate < "$examples_dir/1.ts"
  assert_output "2025-09-01T09:00:00 10"
}

@test "tempo interpolate with 3 observations returns 11 values" {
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

# Additional tests for `tempo interpolate`
# --------------------------------------
# Each test uses a dedicated fixture in examples/ and verifies expected
# output lines.
# Notes:
# - We avoid cases with <2 observations because the current implementation
# may crash.
# - Error-path tests reuse existing *.invalid fixtures as input
# to the interpolate subcommand.

@test "tempo interpolate with no gaps works" {
  # Ensures that when there are no offset gaps, output matches input
  # order and values
  run tempo interpolate <"$examples_dir/dense_nonmonotonic.ts"
  [ "$status" -eq 0 ]
  assert_line --index 0 "2025-09-01T09:00:00 0"
  assert_line --index 1 "2025-09-01T09:00:01 10"
  assert_line --index 2 "2025-09-01T09:00:02 9"
  assert_line --index 3 "2025-09-01T09:00:03 20"
}

@test "tempo interpolate with linear increase works" {
  # 0->5 with values 0->10 -> step = 2 per second
  run tempo interpolate <"$examples_dir/inc_int_step.ts"
  [ "$status" -eq 0 ]
  assert_line --index 0 "2025-09-01T09:00:00 0"
  assert_line --index 1 "2025-09-01T09:00:01 2"
  assert_line --index 2 "2025-09-01T09:00:02 4"
  assert_line --index 3 "2025-09-01T09:00:03 6"
  assert_line --index 4 "2025-09-01T09:00:04 8"
  assert_line --index 5 "2025-09-01T09:00:05 10"
}

@test "tempo interpolate with linear decrease works" {
  # 0->5 with values 10->0 -> step = -2 per second
  run tempo interpolate <"$examples_dir/dec_int_step.ts"
  [ "$status" -eq 0 ]
  assert_line --index 0 "2025-09-01T09:00:00 10"
  assert_line --index 1 "2025-09-01T09:00:01 8"
  assert_line --index 2 "2025-09-01T09:00:02 6"
  assert_line --index 3 "2025-09-01T09:00:03 4"
  assert_line --index 4 "2025-09-01T09:00:04 2"
  assert_line --index 5 "2025-09-01T09:00:05 0"
}

@test "tempo interpolate with non-integer positive step works" {
  # 0->4 with -> integer division step = 2 (remainder ignored)
  run tempo interpolate <"$examples_dir/nonint_pos_step.ts"
  [ "$status" -eq 0 ]
  assert_line --index 0 "2025-09-01T09:00:00 0"
  assert_line --index 1 "2025-09-01T09:00:01 2"
  assert_line --index 2 "2025-09-01T09:00:02 4"
  assert_line --index 3 "2025-09-01T09:00:03 6"
  assert_line --index 4 "2025-09-01T09:00:04 10"
}

@test "tempo interpolate with non-integer negative step work" {
  # 0->4 with values 10->1 -> integer division step = -2
  run tempo interpolate <"$examples_dir/nonint_neg_step.ts"
  [ "$status" -eq 0 ]
  assert_line --index 0 "2025-09-01T09:00:00 10"
  assert_line --index 1 "2025-09-01T09:00:01 8"
  assert_line --index 2 "2025-09-01T09:00:02 6"
  assert_line --index 3 "2025-09-01T09:00:03 4"
  assert_line --index 4 "2025-09-01T09:00:04 1"
}

@test "tempo interpolate with zero step plateau then jump at end" {
  # 0->10 with values 0->1 -> integer division step = 0 => plateau of 0 then final 1
  run tempo interpolate <"$examples_dir/zero_step_plateau.ts"
  [ "$status" -eq 0 ]
  assert_line --index 0 "2025-09-01T09:00:00 0"
  assert_line --index 1 "2025-09-01T09:00:01 0"
  assert_line --index 9 "2025-09-01T09:00:09 0"
  assert_line --index 10 "2025-09-01T09:00:10 1"
}

@test "tempo interpolate with mixed segments up/flat/down/zero-step works" {
  # Combines different segment behaviors to stress the algorithm
  run tempo interpolate <"$examples_dir/mixed_segments.ts"
  [ "$status" -eq 0 ]
  assert_line --index 0 "2025-09-01T09:00:00 5"
  assert_line --index 1 "2025-09-01T09:00:01 7"
  assert_line --index 2 "2025-09-01T09:00:02 9"
  assert_line --index 3 "2025-09-01T09:00:03 9"
  assert_line --index 4 "2025-09-01T09:00:04 9"
  assert_line --index 5 "2025-09-01T09:00:05 9"
  assert_line --index 9 "2025-09-01T09:00:09 8"
  assert_line --index 10 "2025-09-01T09:00:10 8"
  assert_line --index 19 "2025-09-01T09:00:19 9"
}

@test "tempo interpolate with unordered input offsets works" {
  # timeseries_add_observation sorts by offset; interpolation then proceeds
  run tempo interpolate <"$examples_dir/unordered_offsets.ts"
  [ "$status" -eq 0 ]
  assert_line --index 0 "2025-09-01T09:00:00 0"
  assert_line --index 5 "2025-09-01T09:00:05 10"
}

@test "tempo interpolate with duplicate offsets -> last value wins" {
  # Duplicate offset 5 is overwritten with last value (20), affecting steps
  run tempo interpolate <"$examples_dir/dup_offsets.ts"
  [ "$status" -eq 0 ]
  assert_line --index 1 "2025-09-01T09:00:01 4"
  assert_line --index 5 "2025-09-01T09:00:05 20"
  assert_line --index 10 "2025-09-01T09:00:10 30"
}

@test "tempo interpolate with negative values and sign flip" {
  # 0->4 with10 -> step = +5
  run tempo interpolate <"$examples_dir/neg_sign_flip.ts"
  [ "$status" -eq 0 ]
  assert_line --index 0 "2025-09-01T09:00:00 -10"
  assert_line --index 1 "2025-09-01T09:00:01 -5"
  assert_line --index 2 "2025-09-01T09:00:02 0"
  assert_line --index 3 "2025-09-01T09:00:03 5"
  assert_line --index 4 "2025-09-01T09:00:04 10"
}

@test "tempo interpolate with large gap under MAX_SIZE capacity" {
  # Verifies behavior when many points are inserted but within capacity
  run tempo interpolate <"$examples_dir/large_gap_100.ts"
  [ "$status" -eq 0 ]
  assert_line --index 0 "2025-09-01T09:00:00 0"
  assert_line --index 50 "2025-09-01T09:00:50 50"
  # +100 seconds from 09:00:00 -> 09:01:40
  assert_line --index 100 "2025-09-01T09:01:40 100"
}

@test "tempo interpolate with invalid observation format exit 2" {
  # Parser should reject malformed observation lines even for interpolate
  run tempo interpolate < "$examples_dir/wrong_char_observation.invalid"
  [ "$status" -eq 2 ]
  assert_output "error: invalid observation format (0:10)"
}

@test "tempo interpolate with negative offset exit with code 2" {
  # Negative offsets are not allowed
  run tempo interpolate <"$examples_dir/negative_offset.invalid"
  [ "$status" -eq 2 ]
  assert_output "error: invalid offset (-30 10)"
}

@test "tempo interpolate with invalid datetime exit with code 2" {
  # First line must be a valid RFC3339-like datetime
  run tempo interpolate <"$examples_dir/wrong_char_time.invalid"
  [ "$status" -eq 2 ]
  assert_output "error: invalid datetime format (should be YYYY-mm-DDTHH:MM:SS)"
}
