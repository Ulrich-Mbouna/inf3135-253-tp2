tests = test_tempo test_input test_describe test_show test_memory\
test_dynamic_timeseries
.PHONY: test

test: $(tests)

$(tests):
	bats-core/bin/bats $@.bats
