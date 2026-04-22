# JNI Guardian - Lab 23

## Description
Ce projet Android illustre l'intégration avancée du **NDK (Native Development Kit)** avec une couche de sécurité native. L'objectif est de protéger l'exécution de fonctions métiers sensibles en vérifiant l'intégrité de l'environnement d'exécution avant tout appel C++.

## Fonctionnalités Clés

###  Sécurité Native (C++)
Le projet implémente des mécanismes de protection contre le reverse engineering directement dans `native-lib.cpp` :
*   **Auto-traçage (Anti-Debug) :** Utilisation de `ptrace(PTRACE_TRACEME)` pour détecter si un débogueur (comme GDB ou LLDB) est déjà attaché au processus.
*   **Scan de la mémoire :** Analyse du fichier `/proc/self/maps` pour détecter la présence de frameworks d'instrumentation dynamique tels que **Frida**, **Xposed** ou **Magisk**.

###  Logique Métier JNI
Si l'environnement est jugé sûr (`isDebugDetected() == false`), l'application autorise l'accès aux fonctions suivantes :
*   `helloFromJNI()` : Message de bienvenue sécurisé.
*   `factorial(int n)` : Calcul de factoriel en C++.
*   `reverseString(String s)` : Manipulation et inversion de chaînes de caractères.
*   `sumArray(int[] values)` : Traitement de tableaux Java en natif.

### Interface Utilisateur
*   **État Sécurisé (Vert) :** Affiche les résultats des calculs JNI.
*   **État Compromis (Rouge) :** Affiche une alerte de sécurité et bloque l'accès aux données métiers (opacité réduite et messages d'erreur).

## Technologies Utilisées
*   **Langages :** Java, C++
*   **Frameworks :** Android NDK, JNI, CMake
*   **Système :** Linux/Android API (ptrace, procfs)
## DEMO
<img width="477" height="776" alt="Capture d&#39;écran 2026-04-22 193614" src="https://github.com/user-attachments/assets/c7e03d81-1b00-4d25-bb5f-04b6b51605c1" />
<img width="487" height="743" alt="Capture d&#39;écran 2026-04-22 160106" src="https://github.com/user-attachments/assets/4e6e5a03-398f-4657-8e29-e19c95cd8985" />
