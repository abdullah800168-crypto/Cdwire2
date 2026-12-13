LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE    := cdwire
LOCAL_SRC_FILES := main.cpp il2cpp.cpp menu.cpp aimbot.cpp chams.cpp bypass.cpp
LOCAL_LDLIBS    := -llog -landroid -lEGL -lGLESv2 -lz
LOCAL_CPPFLAGS  := -std=c++17 -fvisibility=hidden -O2 -Ijni/dobby_lib/include -Ijni/imgui -Ijni/imgui/backends
LOCAL_ARM_MODE  := arm
include $(BUILD_SHARED_LIBRARY)
