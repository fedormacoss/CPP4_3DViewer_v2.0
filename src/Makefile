CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Werror -fPIC
QT_CFLAGS := $(shell pkg-config --cflags Qt5Widgets Qt5Core Qt5OpenGL Qt5Gui)
QT_LIBS := $(shell pkg-config --libs Qt5Widgets Qt5Core Qt5OpenGL Qt5Gui) -lGL -lGLU
INCLUDE_FLAGS := -I. -Icontroller -Imodel -Iutility -Iview -Iview/opengl_widget

# Тестовые файлы
TEST_SRC := \
    tests/test_model.cc \
    tests/test_obj_parser.cc

# Пути для объектных файлов тестов
TEST_BUILD_DIR := obj/tests
TEST_OBJ := $(patsubst tests/%.cc, $(TEST_BUILD_DIR)/%.o, $(TEST_SRC))
TEST_TARGET := test_runner

COVERAGE_FLAGS = -fprofile-arcs -ftest-coverage

# Основные исходники
SRC_DIR := .
OBJ_DIR := obj
MOC_DIR := moc
COV_OBJ_DIR := obj_cov

SRC := \
    main.cc \
    model/model.cc \
    view/main_window.cc \
    view/opengl_widget/opengl_widget.cc \
    utility/obj_parser.cc \
    view/control_panel.cc

MOC_HEADERS := \
    view/main_window.h \
    view/opengl_widget/opengl_widget.h \
    view/control_panel.h

# Генерация MOC файлов
MOC_SOURCES := \
    $(MOC_DIR)/view/main_window.moc.cpp \
    $(MOC_DIR)/view/opengl_widget/opengl_widget.moc.cpp \
    $(MOC_DIR)/view/control_panel.moc.cpp

OBJ := $(addprefix $(OBJ_DIR)/, $(SRC:.cc=.o))
MOC_OBJ := $(MOC_SOURCES:$(MOC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
COV_OBJ := $(addprefix $(COV_OBJ_DIR)/, $(SRC:.cc=.o))
COV_MOC_OBJ := $(MOC_SOURCES:$(MOC_DIR)/%.cpp=$(COV_OBJ_DIR)/%.o)

all: 3DViewer

$(COV_OBJ_DIR)/%.o: %.cc
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) $(QT_CFLAGS) $(INCLUDE_FLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: %.cc
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(QT_CFLAGS) $(INCLUDE_FLAGS) -c $< -o $@

$(MOC_DIR)/view/%.moc.cpp: view/%.h
	@mkdir -p $(dir $@)
	moc $(QT_CFLAGS) $(INCLUDE_FLAGS) $< -o $@

$(MOC_DIR)/view/opengl_widget/%.moc.cpp: view/opengl_widget/%.h
	@mkdir -p $(dir $@)
	moc $(QT_CFLAGS) $(INCLUDE_FLAGS) $< -o $@

$(OBJ_DIR)/%.o: $(MOC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(QT_CFLAGS) $(INCLUDE_FLAGS) -c $< -o $@

# Правило для объектных файлов MOC с покрытием
$(COV_OBJ_DIR)/%.o: $(MOC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) $(QT_CFLAGS) $(INCLUDE_FLAGS) -c $< -o $@

3DViewer: $(OBJ) $(MOC_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(QT_LIBS)

$(TEST_BUILD_DIR)/%.o: tests/%.cc
	@mkdir -p $(TEST_BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDE_FLAGS) -c $< -o $@

# Исправленное правило для тестового раннера
$(TEST_TARGET): $(TEST_OBJ) \
                $(COV_OBJ_DIR)/model/model.o \
                $(COV_OBJ_DIR)/utility/obj_parser.o \
                $(COV_OBJ_DIR)/view/main_window.o \
                $(COV_OBJ_DIR)/view/opengl_widget/opengl_widget.o \
                $(COV_OBJ_DIR)/view/control_panel.o \
                $(COV_MOC_OBJ)  # Добавлены MOC объекты с покрытием
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) $^ -o $@ $(QT_LIBS) -lgtest -lgtest_main -lpthread -lgcov

test: $(TEST_TARGET)
	./$(TEST_TARGET)

coverage: $(TEST_TARGET)
	./$(TEST_TARGET)
	@mkdir -p coverage_report
	gcovr --root ./ \
		--filter='controller/' \
		--filter='model/' \
		--filter='utility/' \
		--filter='view/' \
		--exclude='tests/' \
		--exclude='moc/' \
		--exclude='obj/' \
		--exclude='obj_cov/' \
		--exclude='coverage_report/' \
		--exclude='moc_.*' \
		--exclude='qrc_.*' \
		--exclude='unused' \
		--exclude='/usr/.*' \
		--html-details coverage_report/coverage.html \
		--print-summary \
		--gcov-executable /usr/bin/gcov \
		--keep \
		--verbose
	rm -rf ./*.gcov

clean:
	rm -rf $(OBJ_DIR) $(MOC_DIR) $(COV_OBJ_DIR) 3DViewer $(TEST_TARGET)
	rm -rf ./*.gcov
	rm -rf ./coverage_report

install:
	mkdir -p $(DESTDIR)/usr/bin
	cp 3DViewer $(DESTDIR)/usr/bin

uninstall:
	rm -f $(DESTDIR)/usr/bin/3DViewer

dist:
	tar -czvf 3DViewer.tar.gz controller model utility view main.cc Makefile

.PHONY: all clean install uninstall dist test coverage