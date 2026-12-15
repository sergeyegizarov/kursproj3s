CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
LDFLAGS = -lcrypto
UTPP_LIBS = -lUnitTest++ -lpthread

SRC_DIR = src
OBJ_DIR = obj
SRV_TARGET = server
MTEST_TARGET = mod_tests
FUNC_TARGET = func_tests

SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

SERVER_SRCS = $(filter-out $(SRC_DIR)/main.cpp, $(wildcard $(SRC_DIR)/*.cpp))
SERVER_OBJS = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SERVER_SRCS))

TEST_SRC = mod_tests.cpp
FTESTS_SRC = func_tests.cpp

all: $(SRV_TARGET) $(MTEST_TARGET) $(FUNC_TARGET)
#Сервер
$(SRV_TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(SRV_TARGET) $(OBJS) $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@
#Модульные тесты	
$(MTEST_TARGET): $(SERVER_OBJS) $(TEST_SRC) | $(OBJ_DIR)
	@echo "=== Building Tests ==="
	$(CXX) $(CXXFLAGS) -I$(SRC_DIR) -o $@ $(SERVER_OBJS) $(TEST_SRC) $(LDFLAGS) $(UTPP_LIBS)
	@echo "=== Running Tests ==="
	./$(MTEST_TARGET)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@
mod_tests:$(MTEST_TARGET)
#Функциональные тесты
$(FUNC_TARGET): $(SERVER_OBJS) $(OBJ_DIR)/functional_tests.o | $(OBJ_DIR)
	@echo "=== Building Functional Tests ==="
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS) $(UTPP_LIBS)
	@echo "=== Running Functional Tests ==="
	./$(FUNC_TARGET)

$(OBJ_DIR)/functional_tests.o: func_tests.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@
func_tests:$(FUNC_TARGET)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR) $(SRV_TARGET) $(MTEST_TARGET) $(FUNC_TARGET)

.PHONY: all clean
