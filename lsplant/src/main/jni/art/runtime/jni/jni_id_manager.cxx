module;

#include "logging.hpp"
#include <android/log.h>

export module lsplant:jni_id_manager;

import :art_method;
import :common;
import :clazz;
import :handle;
import hook_helper;

namespace lsplant::art::jni {

export class JniIdManager {
private:
    inline static auto EncodeGenericId_ =
        ("_ZN3art3jni12JniIdManager15EncodeGenericIdINS_9ArtMethodEEEjNS_16ReflectiveHandleIT_EE"_sym |
         "_ZN3art3jni12JniIdManager15EncodeGenericIdINS_9ArtMethodEEEmNS_16ReflectiveHandleIT_EE"_sym)
            .hook
            ->*[]<MemBackup auto backup>(JniIdManager *thiz,
                                         ReflectiveHandle<ArtMethod> method) static -> uintptr_t {
        // [ScllQk DIAG] trace backup encoding path
        __android_log_print(ANDROID_LOG_ERROR, "SCLDIAG",
                            "EncodeGenericId1 this=%p method=%p isBackup=%p cls=%s",
                            (void*)thiz, (void*)method.Get(), (void*)IsBackup(method.Get()),
                            method.Get()->PrettyMethod().c_str());
        if (auto *target = IsBackup(method.Get()); target) {
            __android_log_print(ANDROID_LOG_ERROR, "SCLDIAG", "EncodeGenericId1 HIT -> %p", (void*)target);
            method.Set(target);
        }
        return backup(thiz, method);
    };

    inline static auto EncodeGenericIdWithClass_ =
        ("_ZN3art3jni12JniIdManager15EncodeGenericIdINS_9ArtMethodEEEjNS_6HandleINS_6mirror5ClassEEENS_16ReflectiveHandleIT_EE"_sym |
         "_ZN3art3jni12JniIdManager15EncodeGenericIdINS_9ArtMethodEEEmNS_6HandleINS_6mirror5ClassEEENS_16ReflectiveHandleIT_EE"_sym)
            .hook
            ->*[]<MemBackup auto backup>(JniIdManager *thiz, Handle<mirror::Class> klass,
                                         ReflectiveHandle<ArtMethod> method) static -> uintptr_t {
        // [ScllQk DIAG] trace backup encoding path (with class variant)
        __android_log_print(ANDROID_LOG_ERROR, "SCLDIAG",
                            "EncodeGenericId2 this=%p klass=%p method=%p isBackup=%p cls=%s",
                            (void*)thiz, (void*)klass.Get(), (void*)method.Get(), (void*)IsBackup(method.Get()),
                            method.Get()->PrettyMethod().c_str());
        if (auto *target = IsBackup(method.Get()); target) {
            __android_log_print(ANDROID_LOG_ERROR, "SCLDIAG", "EncodeGenericId2 HIT -> %p", (void*)target);
            method.Set(target);
        }
        return backup(thiz, klass, method);
    };

public:
    static bool Init(bool java_debuggable, const HookHandler &handler) {
        int sdk_int = GetAndroidApiLevel();
        if (sdk_int >= kSdkR) {
            if (java_debuggable && !handler(EncodeGenericIdWithClass_, EncodeGenericId_)) {
                LOGW("Failed to hook EncodeGenericId, attaching debugger may crash the process");
            }
        }
        return true;
    }
};

}  // namespace lsplant::art::jni
