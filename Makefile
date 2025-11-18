CXX = g++
CXXFLAGS = -std=c++17 -g -Wall
LDFLAGS = 
RM = rm -f

BIN_DIR = bin
BUILD_DIR = build
SRC_DIR = src
FUNC_TEST_DIR = test/funcional
UNIT_TEST_DIR = test/unit

INCLUDES = -I$(SRC_DIR) -I$(FUNC_TEST_DIR) -I$(UNIT_TEST_DIR)

LIB_OBJ = $(BUILD_DIR)/$(SRC_DIR)/system.o $(BUILD_DIR)/$(SRC_DIR)/flow.o $(BUILD_DIR)/$(SRC_DIR)/model.o

MAIN_PROD_OBJ = $(BUILD_DIR)/$(SRC_DIR)/main.o

FUNC_TEST_OBJ = $(BUILD_DIR)/$(FUNC_TEST_DIR)/main.o $(BUILD_DIR)/$(FUNC_TEST_DIR)/funcional_tests.o

UNIT_TEST_OBJ = $(BUILD_DIR)/$(UNIT_TEST_DIR)/main.o $(BUILD_DIR)/$(UNIT_TEST_DIR)/unit_tests.o

TARGET_PROD = $(BIN_DIR)/myvensim
TARGET_FUNC = $(BIN_DIR)/func_test
TARGET_UNIT = $(BIN_DIR)/unit_test

BUILD_DIRS = $(BUILD_DIR)/$(SRC_DIR) \
             $(BUILD_DIR)/$(FUNC_TEST_DIR) \
             $(BUILD_DIR)/$(UNIT_TEST_DIR)

.PHONY: all clean

all: $(TARGET_PROD) $(TARGET_FUNC) $(TARGET_UNIT)

$(BIN_DIR):
	@mkdir -p $(BIN_DIR)


$(TARGET_PROD): $(MAIN_PROD_OBJ) $(LIB_OBJ) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(TARGET_FUNC): $(FUNC_TEST_OBJ) $(LIB_OBJ) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(TARGET_UNIT): $(UNIT_TEST_OBJ) $(LIB_OBJ) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)



$(BUILD_DIR)/$(SRC_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)/$(SRC_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/$(FUNC_TEST_DIR)/%.o: $(FUNC_TEST_DIR)/%.cpp | $(BUILD_DIR)/$(FUNC_TEST_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/$(UNIT_TEST_DIR)/%.o: $(UNIT_TEST_DIR)/%.cpp | $(BUILD_DIR)/$(UNIT_TEST_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIRS):
	@mkdir -p $@


clean:
	@echo "Limpando diretórios build/ e bin/..."
	$(RM) -r $(BIN_DOR) $(BUILD_DIR)