#include "matrix.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

// une matrice de taille rows x cols
t_matrix createMatrix(int rows, int cols) {
    t_matrix matrix;
    matrix.rows = rows;
    matrix.cols = cols;

    matrix.data = (float**)malloc(rows * sizeof(float*));
    for (int i = 0; i < rows; i++) {
        matrix.data[i] = (float*)malloc(cols * sizeof(float));
    }

    return matrix;
}

//une matrice n x n remplie de zéros
t_matrix createZeroMatrix(int n) {
    t_matrix matrix = createMatrix(n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            matrix.data[i][j] = 0.0f;
        }
    }
    return matrix;
}

// Libere la mémoire de la matrice
void freeMatrix(t_matrix* matrix) {
    for (int i = 0; i < matrix->rows; i++) {
        free(matrix->data[i]);
    }
    free(matrix->data);
    matrix->rows = 0;
    matrix->cols = 0;
}

// Convertit une liste d'adjacence en matrice
t_matrix adjacencyListToMatrix(liste_adjacence* graph) {
    int n = graph->taille;
    t_matrix matrix = createZeroMatrix(n);

    for (int i = 0; i < n; i++) {
        arrete_t* current = graph->liste_arretes[i].head;
        while (current != NULL) {
            // Les sommets commencent à 1 dans le fichier, mais à 0 dans le tableau
            int depart = current->sommet_depart - 1;
            int arrivee = current->sommet_arrive - 1;
            matrix.data[depart][arrivee] = current->probabilite;
            current = current->sommet_suivante;
        }
    }

    return matrix;
}

// Multiplie deux matrices
t_matrix multiplyMatrices(t_matrix A, t_matrix B) {
    if (A.cols != B.rows) {
        printf("Erreur: Dimensions incompatibles pour la multiplication\n");
        return createZeroMatrix(1);
    }

    t_matrix result = createZeroMatrix(A.rows);

    for (int i = 0; i < A.rows; i++) {
        for (int j = 0; j < B.cols; j++) {
            float sum = 0.0f;
            for (int k = 0; k < A.cols; k++) {
                sum += A.data[i][k] * B.data[k][j];
            }
            result.data[i][j] = sum;
        }
    }

    return result;
}     

// Puissance de Matrice
t_matrix matrixPower(t_matrix M, int exponent) {
    

    if (exponent == 1) {
		// Retourner une COPIE de M, pas M elle-même, éviter des problèmes de gestion mémoire
        t_matrix result = createMatrix(M.rows, M.cols);
        for (int i = 0; i < M.rows; i++) {
            for (int j = 0; j < M.cols; j++) {
                result.data[i][j] = M.data[i][j];
            }
        }
        return result;
    }

    // APPROCHE SÉCURISÉE : éviter l'exponentiation rapide qui cause des bugs
    t_matrix current = createMatrix(M.rows, M.cols);
    t_matrix result = createMatrix(M.rows, M.cols);

    // Initialiser result = M (copie)
    for (int i = 0; i < M.rows; i++) {
        for (int j = 0; j < M.cols; j++) {
            result.data[i][j] = M.data[i][j];
        }
    }

    // Multiplier (exponent - 1) fois
    for (int power = 2; power <= exponent; power++) {
        

        // current = result * M
        t_matrix temp = multiplyMatrices(result, M);

        // Copier temp dans current
        for (int i = 0; i < temp.rows; i++) {
            for (int j = 0; j < temp.cols; j++) {
                current.data[i][j] = temp.data[i][j];
            }
        }

        freeMatrix(&temp);  // Libérer la matrice temporaire

        // Échanger current et result
        for (int i = 0; i < M.rows; i++) {
            for (int j = 0; j < M.cols; j++) {
                result.data[i][j] = current.data[i][j];
            }
        }
    }

    freeMatrix(&current);
    return result;
}


float matrixDifference(t_matrix A, t_matrix B) {
    float diff = 0.0f;
    for (int i = 0; i < A.rows; i++) {
        for (int j = 0; j < A.cols; j++) {
            // |A[i][j] - B[i][j]|
			diff += fabs(A.data[i][j] - B.data[i][j]); // somme des différences absolues
        }
    }
    return diff;
}

// Fonction pour afficher une matrice
void printMatrix(t_matrix matrix) {
    printf("Matrice %dx%d:\n", matrix.rows, matrix.cols);
    for (int i = 0; i < matrix.rows; i++) {
        printf("[ ");
        for (int j = 0; j < matrix.cols; j++) {
            printf("%7.3f ", matrix.data[i][j]);  // %6.2f = 6 caractères, 2 décimales
        }
        printf("]\n");
    }
    printf("\n");
}



/**
 * Trouve la distribution limite d'un graphe de Markov
 *
 * Cherche quand M^n ≈ M^(n-1), ce qui signifie qu'on a trouvé
 * la distribution qui ne change plus (distribution stationnaire)
 */
void findLimit(liste_adjacence* graphe, float epsilon) {
    // Créer la matrice M à partir du graphe
    t_matrix M = adjacencyListToMatrix(graphe);

    // Commencer avec M^1 (la matrice originale)
    t_matrix M_prev = matrixPower(M, 1);
    t_matrix M_curr;

    int step = 1;
    float diff;
    int stuck_count = 0;
    float last_diff = 1000.0f; // Valeur initiale très grande

    printf("Recherche de la distribution limite...\n");
    printf("Précision demandée: %.3f\n", epsilon);

    // Boucle jusqu'à ce que les matrices soient très proches
    do {
        step++;

        // Calculer M^step (M puissance step)
        M_curr = matrixPower(M, step);

        // Comparer M^step avec M^(step-1)
        diff = matrixDifference(M_curr, M_prev);

        printf("Étape %d: différence = %.6f\n", step, diff);

        // Vérifier si on stagne (la différence ne diminue plus)
        if (fabs(diff - last_diff) < 0.0001f) {
            stuck_count++;
            if (stuck_count > 3) {
                printf("La différence ne diminue plus - arrêt\n");
                break;
            }
        }
        else {
            stuck_count = 0; // La différence diminue, on continue
        }

        // Sauvegarder la différence pour la prochaine comparaison
        last_diff = diff;

        // Préparer l'étape suivante
        freeMatrix(&M_prev);    // Libérer l'ancienne matrice
        M_prev = M_curr;        // Garder la nouvelle pour la prochaine comparaison

    } while (diff > epsilon && step < 50); // Arrêt si assez proche ou trop d'étapes

    // Afficher le résultat
    printf("\n");
    if (diff <= epsilon) {
        printf("✅ SUCCÈS: Distribution trouvée en %d étapes\n", step);
        printf("   Dernière différence: %.6f\n", diff);
    }
    else {
        printf("❌ ARRÊT: Limite de sécurité atteinte\n");
        printf("   Étape %d, différence: %.6f\n", step, diff);
        printf("   Le graphe pourrait être périodique\n");
    }
    printf("\n");

    // Afficher la distribution finale
    printf("Distribution limite M^%d:\n", step);
    printMatrix(M_curr);

    // Nettoyer la mémoire
    freeMatrix(&M_curr);
    freeMatrix(&M);
}



t_matrix extraireSousMatrice(t_matrix matrice_complete, t_partition partition, int index_classe) {
    printf("🔍 Extraction sous-matrice pour la classe %d...\n", index_classe);

    // VÉRIFICATION 1: L'indice est-il valide ?
    if (index_classe < 0 || index_classe >= partition.taille) {
        printf("❌ Erreur: Indice de classe invalide %d (doit être entre 0 et %d)\n",
            index_classe, partition.taille - 1);
        return createZeroMatrix(1);
    }

    // RÉCUPÉRER la classe demandée
    t_classe classe = partition.classes[index_classe];

    printf("   Classe %s: { ", classe.nom);
    for (int i = 0; i < classe.taille; i++) {
        printf("%d ", classe.sommets[i]);
    }
    printf("}\n");

    // VÉRIFICATION 2: La classe a-t-elle des sommets ?
    if (classe.taille == 0) {
        printf("❌ Erreur: La classe %d est vide!\n", index_classe);
        return createZeroMatrix(1);
    }

    // CRÉER une nouvelle matrice de la taille de la classe
    t_matrix sous_matrice = createMatrix(classe.taille, classe.taille);

    // REMPLIR la sous-matrice
    for (int i = 0; i < classe.taille; i++) {
        for (int j = 0; j < classe.taille; j++) {
            // Convertir les numéros de sommets en indices de matrice
            // -1 car les sommets commencent à 1, mais les matrices à 0
            int ligne_originale = classe.sommets[i] - 1;
            int colonne_originale = classe.sommets[j] - 1;

            // COPIER la valeur de la matrice originale vers la sous-matrice
            sous_matrice.data[i][j] = matrice_complete.data[ligne_originale][colonne_originale];
        }
    }

    printf("✅ Sous-matrice extraite: %dx%d\n", classe.taille, classe.taille);
    return sous_matrice;
}


void testerSousMatrices(liste_adjacence* graphe, t_partition* partition) {

    // Obtenir la matrice complète
    t_matrix M = adjacencyListToMatrix(graphe);

    printf("Partition (%d classes):\n", partition->taille);
    for (int i = 0; i < partition->taille; i++) {
        printf("Classe %d (%s): { ", i, partition->classes[i].nom);
        for (int j = 0; j < partition->classes[i].taille; j++) {
            printf("%d ", partition->classes[i].sommets[j]);
        }
        printf("}\n");
    }

    // Tester chaque classe
    for (int i = 0; i < partition->taille; i++) {
        printf("\n--- Classe %d (%s) ---\n", i, partition->classes[i].nom);

        t_matrix sous_matrice = extraireSousMatrice(M, *partition, i);
        printf("Sous-matrice:\n");
        printMatrix(sous_matrice);

        freeMatrix(&sous_matrice);
    }

    freeMatrix(&M);
}