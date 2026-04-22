package com.example.jnidemo;

import androidx.appcompat.app.AppCompatActivity;
import android.graphics.Color;
import android.os.Bundle;
import android.widget.TextView;
import android.view.View;

/**
 * JNI Guardian - MainActivity
 * 
 * Cette activité implémente une couche de sécurité native pour détecter
 * les environnements d'exécution compromis (Debug, Frida, Xposed, etc.)
 * avant d'autoriser l'exécution des fonctions métiers en C++.
 */
public class MainActivity extends AppCompatActivity {

    // --- DÉCLARATIONS JNI ---

    /** Vérifie si un débogueur est attaché ou si des libs suspectes sont chargées. */
    public native boolean isDebugDetected();

    /** Méthode métier 1 : Message de bienvenue. */
    public native String helloFromJNI();

    /** Méthode métier 2 : Calcul de factoriel. */
    public native int factorial(int n);

    /** Méthode métier 3 : Inversion de chaîne. */
    public native String reverseString(String s);

    /** Méthode métier 4 : Somme de tableau. */
    public native int sumArray(int[] values);

    static {
        // Chargement de la bibliothèque native compilée via CMake
        System.loadLibrary("native-lib");
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        // Liaison avec les composants de l'interface
        TextView tvStatus  = findViewById(R.id.tvStatus);
        TextView tvHello   = findViewById(R.id.tvHello);
        TextView tvFact    = findViewById(R.id.tvFact);
        TextView tvReverse = findViewById(R.id.tvReverse);
        TextView tvArray   = findViewById(R.id.tvArray);

        // --- ANALYSE DE SÉCURITÉ NATIVE ---
        // On interroge le noyau C++ pour savoir si l'environnement est sûr
        boolean isCompromised = isDebugDetected();

        if (isCompromised) {
            // ACTION DÉFENSIVE : Changement visuel et blocage logique
            tvStatus.setText(getString(R.string.security_warning));
            tvStatus.setTextColor(Color.parseColor("#FF5252")); // Rouge alerte
            tvStatus.setBackgroundResource(R.drawable.bg_card_red);

            String blockedLabel = getString(R.string.blocked_msg);
            
            // Désactivation des affichages métiers
            tvHello.setText(blockedLabel);
            tvFact.setText(blockedLabel);
            tvReverse.setText(blockedLabel);
            tvArray.setText(blockedLabel);

            // Effet visuel de verrouillage (opacité réduite)
            tvHello.setAlpha(0.4f);
            tvFact.setAlpha(0.4f);
            tvReverse.setAlpha(0.4f);
            tvArray.setAlpha(0.4f);

        } else {
            // ÉTAT NORMAL : L'environnement est considéré comme sûr
            tvStatus.setText(getString(R.string.security_ok));
            tvStatus.setTextColor(Color.parseColor("#69F0AE")); // Vert émeraude

            // Exécution des appels JNI métiers
            tvHello.setText(helloFromJNI());
            
            int factResult = factorial(10);
            tvFact.setText("Factoriel(10) = " + factResult);

            String sourceStr = "JNI is powerful!";
            tvReverse.setText("\"" + sourceStr + "\"\n-> " + reverseString(sourceStr));

            int[] data = {10, 20, 30, 40, 50};
            tvArray.setText("Somme du tableau = " + sumArray(data));
        }
    }
}