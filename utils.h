#ifndef __UTILS_H__
#define __UTILS_H__

#include "list.h"

/**
 * Pour la lecture des données dans un fichier text
 */
liste_adjacence *readGraph(const char *filename);

/**
* Pour obtenir l'ID d'un sommet à partir de son indice
*/
char* Id(int i);

#endif