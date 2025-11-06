#!/usr/bin/env bats

setup() {
  # executed before each test
  load 'bats-support/load'
  load 'bats-assert/load'
  root_dir="$(cd "$( dirname "$BATS_TEST_FILENAME" )/.." >/dev/null 2>&1 && pwd)"
  PATH="$root_dir/bin:$PATH"
  examples_dir="$root_dir/examples"
}

# GLobal Constants
ONE_ADDITIONAL_ARGS='a'
TWO_ADDITIONAL_ARGS='a b'
MORE_ADDITIONAL_ARGS='a b 2 51 96 -'
TOO_MANY_ARGS_ERROR_MSG="error: too many arguments to '%s' subcommand\n"
TOO_MANY_ARGS_ERROR_CODE=1
SUBCOMMAND_SHOW='show'
SUBCOMMAND_HELP='help'
SUBCOMMAND_DESCRIBE='describe'

# Additional Arguments tests
# Subcommand help
@test "tempo help with 1 additional arguments returns an error" {
  OUT_REF=$(printf "$TOO_MANY_ARGS_ERROR_MSG" "$SUBCOMMAND_HELP")
  run tempo help "$ONE_ADDITIONAL_ARGS"
  assert_output "$OUT_REF"
  [ "$status" -eq "$TOO_MANY_ARGS_ERROR_CODE" ]
}

@test "tempo help with 2 additional arguments returns an error" {
  OUT_REF=$(printf "$TOO_MANY_ARGS_ERROR_MSG" "$SUBCOMMAND_HELP")
  run tempo help "$TWO_ADDITIONAL_ARGS"
  assert_output "$OUT_REF"
  [ "$status" -eq "$TOO_MANY_ARGS_ERROR_CODE" ]
}
@test "tempo help with more additional arguments returns an error" {
  OUT_REF=$(printf "$TOO_MANY_ARGS_ERROR_MSG" "$SUBCOMMAND_HELP")
  run tempo help "$MORE_ADDITIONAL_ARGS"
  assert_output "$OUT_REF"
  [ "$status" -eq "$TOO_MANY_ARGS_ERROR_CODE" ]
}

# Subcommand show
@test "tempo show with 1 additional arguments returns an error" {
  OUT_REF=$(printf "$TOO_MANY_ARGS_ERROR_MSG" "$SUBCOMMAND_SHOW")
  run tempo show "$ONE_ADDITIONAL_ARGS" < "$examples_dir/2.ts"
  assert_output "$OUT_REF"
  [ "$status" -eq "$TOO_MANY_ARGS_ERROR_CODE" ]
}

@test "tempo show with 2 additional arguments returns an error" {
  OUT_REF=$(printf "$TOO_MANY_ARGS_ERROR_MSG" "$SUBCOMMAND_SHOW")
  run tempo show "$TWO_ADDITIONAL_ARGS" < "$examples_dir/2.ts"
  assert_output "$OUT_REF"
  [ "$status" -eq "$TOO_MANY_ARGS_ERROR_CODE" ]
}
@test "tempo show with more additional arguments returns an error" {
  OUT_REF=$(printf "$TOO_MANY_ARGS_ERROR_MSG" "$SUBCOMMAND_SHOW")
  run tempo show "$MORE_ADDITIONAL_ARGS" < "$examples_dir/2.ts"
  assert_output "$OUT_REF"
  [ "$status" -eq "$TOO_MANY_ARGS_ERROR_CODE" ]
}

# Subcommand describe
@test "tempo describe with 1 additional arguments returns an error" {
  OUT_REF=$(printf "$TOO_MANY_ARGS_ERROR_MSG" "$SUBCOMMAND_DESCRIBE")
  run tempo describe "$ONE_ADDITIONAL_ARGS" < "$examples_dir/2.ts"
  assert_output "$OUT_REF"
  [ "$status" -eq "$TOO_MANY_ARGS_ERROR_CODE" ]
}

@test "tempo describe with 2 additional arguments returns an error" {
  OUT_REF=$(printf "$TOO_MANY_ARGS_ERROR_MSG" "$SUBCOMMAND_DESCRIBE")
  run tempo describe "$TWO_ADDITIONAL_ARGS" < "$examples_dir/2.ts"
  assert_output "$OUT_REF"
  [ "$status" -eq "$TOO_MANY_ARGS_ERROR_CODE" ]
}
@test "tempo describe with more additional arguments returns an error" {
  OUT_REF=$(printf "$TOO_MANY_ARGS_ERROR_MSG" "$SUBCOMMAND_DESCRIBE")
  run tempo describe "$MORE_ADDITIONAL_ARGS" < "$examples_dir/2.ts"
  assert_output "$OUT_REF"
  [ "$status" -eq "$TOO_MANY_ARGS_ERROR_CODE" ]
}