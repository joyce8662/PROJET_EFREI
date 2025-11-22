#ifndef MATRIX_H
#define MATRIX_H

#include "tarjan.h" 

typedef struct {
    float** data;    // Tableau 2D pour stocker les valeurs
    int rows;        // Nombre de lignes
    int cols;        // Nombre de colonnes
} t_matrix;

// Fonctions de base de gestion de matrices
t_matrix createMatrix(int rows, int cols);
t_matrix createZeroMatrix(int n);
void freeMatrix(t_matrix* matrix);
void copyMatrix(t_matrix dest, t_matrix src);
void printMatrix(t_matrix matrix);
// Fonctions de calcul des matrices
t_matrix adjacencyListToMatrix(liste_adjacence* graph);
t_matrix multiplyMatrices(t_matrix A, t_matrix B);
t_matrix matrixPower(t_matrix M, int exponent);
float matrixDifference(t_matrix A, t_matrix B);

// Fonctions pour les graphes de Markov
void findLimit(liste_adjacence* graphe, float epsilon);
t_matrix extraireSousMatrice(t_matrix matrice_complete, t_partition partition, int index_classe);
void testerSousMatrices(liste_adjacence* graphe, t_partition* partition);

#endif