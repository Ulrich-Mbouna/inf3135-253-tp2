tests = test_tempo test_input test_describe test_show test_memory \
test_interpolate test_interpolate_with_option

.PHONY: test

test: $(tests)

$(tests):
	bats-core/bin/bats $@.bats
