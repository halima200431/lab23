#include <jni.h>
#include <string>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <climits>
#include <android/log.h>
#include <sys/ptrace.h>
#include <unistd.h>

// Définition d'un tag unique pour identifier les logs de sécurité
#define SEC_TAG "SHIELD_NATIVE"
#define LOG_SEC(...) __android_log_print(ANDROID_LOG_WARN, SEC_TAG, __VA_ARGS__)

/**
 * MÉTHODE DÉFENSIVE 1 : Auto-traçage via ptrace.
 * En Linux/Android, un processus ne peut être 'tracé' que par un seul parent.
 * Tenter de se tracer soi-même permet de vérifier si un débogueur (GDB/LLDB)
 * occupe déjà ce créneau.
 */
static bool isBeingDebugged() {
    // Si ptrace retourne -1, cela signifie qu'un débogueur est déjà attaché.
    if (ptrace(PTRACE_TRACEME, 0, 1, 0) < 0) {
        LOG_SEC("[!] ALERTE : Un débogueur externe occupe le canal ptrace.");
        return true;
    }
    // Important : libérer l'auto-trace pour ne pas bloquer le système
    ptrace(PTRACE_DETACH, 0, 1, 0);
    return false;
}

/**
 * MÉTHODE DÉFENSIVE 2 : Inspection de la cartographie mémoire.
 * On parcourt les bibliothèques chargées pour détecter des outils d'instrumentation.
 */
static bool scanLoadedLibraries() {
    FILE* fp = fopen("/proc/self/maps", "r");
    if (!fp) return false;

    char buffer[512];
    bool threat_found = false;

    while (fgets(buffer, sizeof(buffer), fp)) {
        // Recherche de signatures connues d'outils de reverse engineering
        if (strstr(buffer, "frida") || strstr(buffer, "xposed") ||
            strstr(buffer, "libfrida") || strstr(buffer, "magisk")) {
            LOG_SEC("[!] SIGNATURE SUSPECTE : %s", buffer);
            threat_found = true;
            break;
        }
    }
    fclose(fp);
    return threat_found;
}

extern "C"
JNIEXPORT jboolean JNICALL
Java_com_example_jnidemo_MainActivity_isDebugDetected(JNIEnv* env, jobject /* this */) {
    // Agrégation des deux signaux de sécurité
    bool result = isBeingDebugged() || scanLoadedLibraries();
    return result ? JNI_TRUE : JNI_FALSE;
}

// --- Les fonctions métier précédentes (Hello, Factorial, etc.) ---

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_jnidemo_MainActivity_helloFromJNI(JNIEnv* env, jobject /* this */) {
    return env->NewStringUTF("Accès sécurisé : Hello depuis le noyau C++ !");
}

extern "C" JNIEXPORT jint JNICALL
Java_com_example_jnidemo_MainActivity_factorial(JNIEnv* env, jobject /* this */, jint n) {
    if (n < 0 || n > 12) return -1;
    int res = 1;
    for (int i = 2; i <= n; i++) res *= i;
    return res;
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_jnidemo_MainActivity_reverseString(JNIEnv* env, jobject /* this */, jstring input) {
    if (input == nullptr) return env->NewStringUTF("");
    const char* str = env->GetStringUTFChars(input, nullptr);
    if (str == nullptr) return env->NewStringUTF("");
    std::string s(str);
    env->ReleaseStringUTFChars(input, str);
    std::reverse(s.begin(), s.end());
    return env->NewStringUTF(s.c_str());
}

extern "C" JNIEXPORT jint JNICALL
Java_com_example_jnidemo_MainActivity_sumArray(JNIEnv* env, jobject /* this */, jintArray arr) {
    if (arr == nullptr) return 0;
    jsize len = env->GetArrayLength(arr);
    jint* elements = env->GetIntArrayElements(arr, nullptr);
    if (elements == nullptr) return 0;
    int sum = 0;
    for (int i = 0; i < len; i++) sum += elements[i];
    env->ReleaseIntArrayElements(arr, elements, 0);
    return sum;
}