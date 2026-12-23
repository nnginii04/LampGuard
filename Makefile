CC      ?= cc
CFLAGS  += -std=c11 -Wall -Wextra -Wconversion -Werror -O0 -g -Iapp -Ithird_party/unity
BUILD   := build
MODULES := headlamp comm_monitor

.PHONY: test coverage clean

test: $(MODULES:%=$(BUILD)/test_%)
	@set -e; for t in $^; do ./$$t; done

$(BUILD)/test_%: test/test_%.c app/%.c $(wildcard app/*.h) third_party/unity/unity.c
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@

# 구문과 분기 커버리지를 화면에 출력한다.
coverage:
	@rm -rf $(BUILD)/cov && mkdir -p $(BUILD)/cov
	@set -e; for m in $(MODULES); do \
	  $(CC) $(CFLAGS) --coverage -c app/$$m.c -o $(BUILD)/cov/$$m.o; \
	  $(CC) $(CFLAGS) --coverage test/test_$$m.c third_party/unity/unity.c $(BUILD)/cov/$$m.o -o $(BUILD)/cov/test_$$m; \
	  ./$(BUILD)/cov/test_$$m > /dev/null; \
	  gcov -b -n -o $(BUILD)/cov $$m.c | grep -A3 "File 'app/$$m.c'"; \
	done

clean:
	rm -rf $(BUILD)
