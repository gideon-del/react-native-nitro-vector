#include <jni.h>
#include <fbjni/fbjni.h>
#include "NitroVectorOnLoad.hpp"

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM* vm, void*) {
  return facebook::jni::initialize(vm, []() {
    margelo::nitro::nitrovector::registerAllNatives();
  });
}
