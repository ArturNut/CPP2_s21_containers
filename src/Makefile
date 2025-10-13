# Настройки компилятора
CXX = g++
CFLAGS = -Wall -Werror -Wextra -std=c++20 -O0 -Iinclude
LDFLAGS = -lgtest -lgcov --coverage -pthread
GCOV_FLAGS = -fprofile-arcs -ftest-coverage # то же самое одним флагом --coverage 

# Находим все .c и .h файлы во всех поддиректориях
SRCS := $(shell find . -type f -name '*.cpp')
HDRS := $(shell find . -type f -name '*.h')

# Директории
BUILD_DIR = build
DIR = includes
TEST_DIR = tests

TEST_DIR_VECTOR = tests/s21_vector_test
TEST_DIR_LIST = tests/s21_list_test
TEST_DIR_STACK = tests/s21_stack_test
TEST_DIR_ARRAY = tests/s21_array_test
TEST_DIR_QUEUE = tests/s21_queue_test

COVERAGE_DIR = coverage
COVERAGE_INFO = $(COVERAGE_DIR)/coverage.info
COVERAGE_HTML = $(COVERAGE_DIR)/html

# Исходные файлы
INCLUDES = $(shell find $(DIR) -type f -name '*.h')
TEST_FILE = $(shell find $(TEST_DIR) -type f -name '*.cpp')

MAIN_FILE = $(TEST_DIR)/main_test.cpp
TEST_FILE_VECTOR = $(shell find $(TEST_DIR_VECTOR) -type f -name '*.cpp') $(MAIN_FILE)
TEST_FILE_LIST = $(shell find $(TEST_DIR_LIST) -type f -name '*.cpp') $(MAIN_FILE)
TEST_FILE_STACK = $(shell find $(TEST_DIR_STACK) -type f -name '*.cpp') $(MAIN_FILE)
TEST_FILE_ARRAY = $(shell find $(TEST_DIR_ARRAY) -type f -name '*.cpp') $(MAIN_FILE)
TEST_FILE_QUEUE = $(shell find $(TEST_DIR_QUEUE) -type f -name '*.cpp') $(MAIN_FILE)

# Генерация имен объектных файлов
TEST_OBJ = $(patsubst $(TEST_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(TEST_FILE))

TEST_VECTOR_OBJ = $(patsubst $(TEST_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(TEST_FILE_VECTOR))
TEST_LIST_OBJ = $(patsubst $(TEST_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(TEST_FILE_LIST))
TEST_STACK_OBJ = $(patsubst $(TEST_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(TEST_FILE_STACK))
TEST_ARRAY_OBJ = $(patsubst $(TEST_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(TEST_FILE_ARRAY))
TEST_QUEUE_OBJ = $(patsubst $(TEST_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(TEST_FILE_QUEUE))

print:
	@echo "$(TEST_VECTOR_OBJ)"

# Целевые файлы
TEST = $(BUILD_DIR)/test

VECTOR = $(BUILD_DIR)/vector_test
LIST = $(BUILD_DIR)/list_test
STACK = $(BUILD_DIR)/stack_test
ARRAY = $(BUILD_DIR)/array_test
QUEUE = $(BUILD_DIR)/queue_test

# Создание директории сборки
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Правило компиляции .o из .c
$(BUILD_DIR)/%.o: $(TEST_DIR)/%.cpp | $(BUILD_DIR)
	@mkdir -p $(dir $@)
	$(CXX) $(CFLAGS) $(GCOV_FLAGS) -c $< -o $@

# Сборка исполняемого файла
$(TEST): $(TEST_OBJ) 
	$(CXX) $(CFLAGS) $^ $(LDFLAGS) -o $@	

$(VECTOR): $(TEST_VECTOR_OBJ) 
	$(CXX) $(CFLAGS) $^ $(LDFLAGS) -o $@

$(LIST): $(TEST_LIST_OBJ) 
	$(CXX) $(CFLAGS) $^ $(LDFLAGS) -o $@

$(STACK): $(TEST_STACK_OBJ) 
	$(CXX) $(CFLAGS) $^ $(LDFLAGS) -o $@

$(ARRAY): $(TEST_ARRAY_OBJ) 
	$(CXX) $(CFLAGS) $^ $(LDFLAGS) -o $@

$(QUEUE): $(TEST_QUEUE_OBJ) 
	$(CXX) $(CFLAGS) $^ $(LDFLAGS) -o $@

# Phony targets
.PHONY: all \		  	
		test \
		gcov_report \			
		clang_format \
		valgrind \
		clean \
		s21_matrix_oop.a \
		test_vector \
		test_list \
		test_stack \
		test_array \
		test_queue

all: gcov_report

test: $(TEST)
	@cd $(BUILD_DIR) && ./test

test_vector: $(VECTOR)
	@cd $(BUILD_DIR) && ./vector_test

test_list: $(LIST)
	@cd $(BUILD_DIR) && ./list_test

test_stack: $(STACK)
	@cd $(BUILD_DIR) && ./stack_test

test_array: $(ARRAY)
	@cd $(BUILD_DIR) && ./array_test

test_queue: $(QUEUE)
	@cd $(BUILD_DIR) && ./queue_test

gcov_report:
	@mkdir -p $(COVERAGE_DIR)
# Генерация lcov отчёта
	lcov --capture --directory . --output-file $(COVERAGE_INFO) --ignore-errors mismatch
	lcov --remove $(COVERAGE_DIR)/coverage.info '/usr/*' 'test' --output-file $(COVERAGE_DIR)/filtered.info
# Генерация HTML
	genhtml $(COVERAGE_DIR)/filtered.info -o $(COVERAGE_HTML)
	@echo "Отчёт доступен в $(COVERAGE_HTML)/index.html"

		
clang_format:
	cp ../materials/linters/.clang-format .clang-format
	clang-format -n $(SRCS) $(HDRS)
	clang-format -i $(SRCS) $(HDRS)
	rm -f .clang-format

valgrind: 
	valgrind --leak-check=full --show-leak-kinds=all  --track-origins=yes --tool=memcheck --log-file=$(TEST)_valgrind_test.txt $(TEST)
# 	valgrind --leak-check=full --show-leak-kinds=all  --track-origins=yes --tool=memcheck --log-file=$(VECTOR)_valgrind_test.txt $(VECTOR)
# 	valgrind --leak-check=full --show-leak-kinds=all  --track-origins=yes --tool=memcheck --log-file=$(LIST_valgrind_test).txt $(LIST)
# 	valgrind --leak-check=full --show-leak-kinds=all  --track-origins=yes --tool=memcheck --log-file=$(STACK)_valgrind_test.txt $(STACK)
# 	valgrind --leak-check=full --show-leak-kinds=all  --track-origins=yes --tool=memcheck --log-file=$(ARRAY)_valgrind_test.txt $(ARRAY)
# 	valgrind --leak-check=full --show-leak-kinds=all  --track-origins=yes --tool=memcheck --log-file=$(QUEUE)_valgrind_test.txt $(QUEUE)

clean:
	@rm -rf $(BUILD_DIR) $(COVERAGE_DIR)