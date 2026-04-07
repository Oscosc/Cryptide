#pragma once

#include <string>

#include "GameStatics.h"
#include "Cell.h"

#define ERROR_PARSING_TOKENS 101
#define ERROR_PARSING_TYPE   102
#define ERROR_PARSING_BOARD  103
#define ERROR_PARSING_STRUCT 104


int getChecksum(const std::string& token);

HexGrid<Cell, 12, 9> getGridSetup(const std::string& token);

/**
 * @brief Structure d'une configuration de jeu (méthode similaire échecs)
 * 
 * ex du livre : A_6534R21_4D1w19b18W14d12g2B15G15
 * 
 * N = Normal (le plateau ne contient que le jeu de base, pas d'indices
 * négatifs)
 * A = Advanced (le plateau contient les indices négatifs et structures
 * noires)
 * 
 * Séparation des zones par un '_' pour la lisibilité
 * 
 * 6 chiffres suivants : ordre des plateaux numérotés, de gauche à droite
 * et de bas en haut.
 * Si le chiffre est précédé d'un R (ex: R4), le plateau est retourné.
 * 
 * Les structures sont placés grâce à leur lettre, et on intercale entre elles
 * le nombre de cases vides successives (de gauche à droite et de bas en haut)
 * B,G,W,D (CAPS letter) : Standing stone
 * b,g,w,d (lower case)  : Abandoned Camp
 * B,b = blue
 * G,g = green
 * W,w = White
 * D,d = dark (Black)
 * 
 * Le dernier nombre peut être retiré et retrouvé par le calcul (sauf si la
 * dernière structure est à la dernière case), mais en pratique on la garde
 * pour faire une checksum sur l'ensemble des espaces.
 * 
 * Checksum (108 cases au total):
 * - Si la partie est N (normale), checksum à 108 - 6 = 102
 * - Si la partie est A (advanced), checksum à 108 - 8 = 100
 * 
 * @param chain chaîne de caractère à parser pour lire la configuration
 * @return HexGrid<Cell, 12, 9> Grille de jeu configurée
 */
HexGrid<Cell, 12, 9> ReadConfiguration(std::string chain);

/**
 * @brief Structure d'une configuration de jeu (méthode similaire échecs)
 * 
 * ex du livre : A_6534R21_4D1w19b18W14d12g2B15G15
 * 
 * N = Normal (le plateau ne contient que le jeu de base, pas d'indices
 * négatifs)
 * A = Advanced (le plateau contient les indices négatifs et structures
 * noires)
 * 
 * Séparation des zones par un '_' pour la lisibilité
 * 
 * 6 chiffres suivants : ordre des plateaux numérotés, de gauche à droite
 * et de bas en haut.
 * Si le chiffre est suivi de R (ex: 4R), le plateau est retourné.
 * 
 * Les structures sont placés grâce à leur lettre, et on intercale entre elles
 * le nombre de cases vides successives (de gauche à droite et de bas en haut)
 * B,G,W,D (CAPS letter) : Standing stone
 * b,g,w,d (lower case)  : Abandoned Camp
 * B,b = blue
 * G,g = green
 * W,w = White
 * D,d = dark (Black)
 * 
 * Le dernier nombre peut être retiré et retrouvé par le calcul (sauf si la
 * dernière structure est à la dernière case), mais en pratique on la garde
 * pour faire une checksum sur l'ensemble des espaces.
 * 
 * Checksum (108 cases au total):
 * - Si la partie est N (normale), checksum à 108 - 6 = 102
 * - Si la partie est A (advanced), checksum à 108 - 8 = 100
 * 
 * @param grid Grille de jeu à écrire dans une chaîne compressée
 * @return std::string chaîne de caratère représentant la grille
 */
std::string WriteConfiguration(const HexGrid<Cell, 12, 9>& grid);