CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Werror -fPIC
QT_CFLAGS := $(shell pkg-config --cflags Qt5Widgets Qt5Core Qt5OpenGL Qt5Gui)
QT_LIBS := $(shell pkg-config --libs Qt5Widgets Qt5Core Qt5OpenGL Qt5Gui) -lGL -lGLU
INCLUDE_FLAGS := -I. -Icontroller -Imodel -Iutility -Iview -Iview/opengl_widget

SRC_DIR := .
OBJ_DIR := obj
MOC_DIR := moc

SRC := \
    main.cc \
    controller/controller.cc \
    model/model.cc \
    view/main_window.cc \
    view/opengl_widget/opengl_widget.cc \
    utility/obj_parser.cc \
	view/control_panel.cc

MOC_HEADERS := \
    view/main_window.h \
    view/opengl_widget/opengl_widget.h \
	view/control_panel.h
MOC_SOURCES := $(addprefix $(MOC_DIR)/, $(notdir $(MOC_HEADERS:.h=.moc.cpp)))

OBJ := $(addprefix $(OBJ_DIR)/, $(SRC:.cc=.o))
MOC_OBJ := $(addprefix $(OBJ_DIR)/, $(MOC_SOURCES:.cpp=.o))

all: 3DViewer

$(OBJ_DIR)/%.o: %.cc
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(QT_CFLAGS) $(INCLUDE_FLAGS) -c $< -o $@

$(MOC_DIR)/%.moc.cpp: view/%.h
	@mkdir -p $(@D)
	moc $(QT_CFLAGS) $(INCLUDE_FLAGS) $< -o $@

$(MOC_DIR)/%.moc.cpp: view/opengl_widget/%.h
	@mkdir -p $(@D)
	moc $(QT_CFLAGS) $(INCLUDE_FLAGS) $< -o $@

$(OBJ_DIR)/moc/%.o: $(MOC_DIR)/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(QT_CFLAGS) $(INCLUDE_FLAGS) -c $< -o $@

3DViewer: $(OBJ) $(MOC_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(QT_LIBS)

clean:
	rm -rf $(OBJ_DIR) $(MOC_DIR) 3DViewer

install:
	mkdir -p $(DESTDIR)/usr/bin
	cp 3DViewer $(DESTDIR)/usr/bin

uninstall:
	rm -f $(DESTDIR)/usr/bin/3DViewer

dist:
	tar -czvf 3DViewer.tar.gz controller model utility view main.cc Makefile

.PHONY: all clean install uninstall dist