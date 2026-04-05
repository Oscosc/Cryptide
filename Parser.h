#pragma once

#include <string>
#include <vector>

#include "GameStatics.h"

#define ERROR_PARSING_TOKENS 101
#define ERROR_PARSING_TYPE   102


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
inline HexGrid<Cell, 12, 9> ReadConfiguration(std::string chain) {
    std::string delimiter = "_";

    // Source - https://stackoverflow.com/a/14266139
    // Posted by Vincenzo Pii, modified by community. See post 'Timeline' for change history
    // Retrieved 2026-04-03, License - CC BY-SA 4.0
    std::vector<std::string> tokens;
    size_t pos = 0;
    std::string token;
    while ((pos = chain.find(delimiter)) != std::string::npos) {
        token = chain.substr(0, pos);
        tokens.push_back(token);
        chain.erase(0, pos + delimiter.length());
    }
    tokens.push_back(chain);

    // Tokens quantity verification ---------------------------------------------------------------
    if (tokens.size() != 3) {
        std::cout << "Parsing error : Expected 3 tokens <TYPE>_<BOARDS>_<STRUCTURES> but "
            << tokens.size() << " were found.\n";
        exit(ERROR_PARSING_TOKENS);
    }
    std::string type       = tokens[0];
    std::string boards     = tokens[1];
    std::string structures = tokens[2];

    // Retrieving checksum expected value ---------------------------------------------------------
    if(type.size() != 1) {
        std::cout << "Parsing error : Expected a game type with one letter format but " << type.size()
            << " were given.\n";
        exit(ERROR_PARSING_TYPE);
    }

    int checksumReference = 0;
    if (type[0] == 'N') checksumReference = 102;
    else if (type[0] == 'A') checksumReference = 100;
    else {
        std::cout << "Parsing error : Expected a game of type Normal (N) or type Advanced (A), but unknown type '"
            << type[0] << "' was found.\n";
        exit(ERROR_PARSING_TYPE);
    }


    return HexGrid<Cell, 12, 9>();
}

/**
 * @brief Structure d'une configuration de jeu (méthode similaire échecs)
 * 
 * ex du livre : A_65342R1_4D1w19b18W14d12g2B15G15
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
inline std::string WriteConfiguration(const HexGrid<Cell, 12, 9>& grid);