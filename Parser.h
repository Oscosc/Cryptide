#pragma once

#include <string>
#include <vector>
#include <map>

#include "GameStatics.h"
#include "Cell.h"

#define ERROR_PARSING_TOKENS 101
#define ERROR_PARSING_TYPE   102
#define ERROR_PARSING_BOARD  103
#define ERROR_PARSING_STRUCT 104


int getChecksum(const std::string& token) {
    if(token.size() != 1) {
        std::cout << "Parsing error : Expected a game type with one letter format but " << token.size()
            << " were given.\n";
        exit(ERROR_PARSING_TYPE);
    }

    int checksumReference = 0;
    if (token[0] == 'N') checksumReference = 102;
    else if (token[0] == 'A') checksumReference = 100;
    else {
        std::cout << "Parsing error : Expected a game of type Normal (N) or type Advanced (A), but unknown type '"
            << token[0] << "' was found.\n";
        exit(ERROR_PARSING_TYPE);
    }

    return checksumReference;
}

HexGrid<Cell, 12, 9> getGridSetup(const std::string& token) {
    bool used[6] = {false, false, false, false, false, false};
    HexGrid<Cell, 6, 3> boards[6];
    bool reversed = false;
    int i = 0;

    for (char val : token) {
        if (val == 'R') {
            reversed = true;
        } else {
            int value = val - '0';
            if (value < 1 || value > 6) {
                std::cout << "Parsing error : Expected a board id between 1 and 6, but " << value
                    << " was found.\n";
                exit(ERROR_PARSING_BOARD);
            }

            if (used[value - 1]) {
                std::cout << "Parsing error : Board " << value << " already used in this configuration.\n";
                exit(ERROR_PARSING_BOARD);
            }

            boards[i] = reversed ? BOARDS[value - 1].invert() : BOARDS[value - 1];
            reversed = false;
            used[value - 1] = true;
            i++;
        }
    }

    bool usedCheck = true;
    for (int j = 0; j < 6; j++) {
        if (!used[j]) {
            std::cout << "Parsing error : Board " << j+1 << " is not used in this configuration.\n";
            usedCheck = false;
        }
    } if (!usedCheck) exit(ERROR_PARSING_BOARD);

    if (reversed) std::cout << "Parsing warning : 'R' at the end of the BOARDS token is useless.\n";

    // Creating the final board with ordered sub-boards
    
    auto boardTop = boards[0].concatHorizontaly(boards[1]); 
    auto boardMid = boards[2].concatHorizontaly(boards[3]); 
    auto boardBot = boards[4].concatHorizontaly(boards[5]);
    
    return boardTop.concatVerticaly(boardMid.concatVerticaly(boardBot));
}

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

    int checksumReference = getChecksum(type);

    HexGrid<Cell, 12, 9> finalBoard = getGridSetup(boards);

    std::map<char, Structure> charToStruct = {
        {'B', Structure(Structure::Color::Blue,  Structure::Type::StandingStone)},
        {'b', Structure(Structure::Color::Blue,  Structure::Type::AbandonedCamp)},
        {'G', Structure(Structure::Color::Green, Structure::Type::StandingStone)},
        {'g', Structure(Structure::Color::Green, Structure::Type::AbandonedCamp)},
        {'W', Structure(Structure::Color::White, Structure::Type::StandingStone)},
        {'w', Structure(Structure::Color::White, Structure::Type::AbandonedCamp)},
        {'D', Structure(Structure::Color::Black, Structure::Type::StandingStone)},
        {'d', Structure(Structure::Color::Black, Structure::Type::AbandonedCamp)},
    };

    int totalCounter = 0;
    int currentCounter = 0;
    for (char key : structures) {

        int keyVal = key - '0';

        // Number value
        if (0 <= keyVal && keyVal <= 9) {
            currentCounter = currentCounter * 10 + keyVal;
        } else {
            auto it = charToStruct.find(key);
            if (it == charToStruct.end()) {
                std::cout << "Parsing error : Character '" << key << "' do not correspond to any structure.\n";
                exit(ERROR_PARSING_STRUCT);
            }

            // Reset current counter
            totalCounter += currentCounter;
            currentCounter = 0;

            if (totalCounter >= 108) {
                std::cout << "Parsing error : Total spaces count between structures do not verify the checksum.\n";
                exit(ERROR_PARSING_STRUCT);
            }

            int x = totalCounter % finalBoard.width();
            int y = totalCounter / finalBoard.width();
            finalBoard[x][y].structure = it->second;

            totalCounter += 1; // To count added cell
        }
    }
    totalCounter += currentCounter;

    if (totalCounter != 108) {
        std::cout << "Parsing error : checksum not verified, expected a total of 108 cells but the token contains "
            << totalCounter << "\n";
        exit(ERROR_PARSING_STRUCT);
    }

    return finalBoard;
}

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
inline std::string WriteConfiguration(const HexGrid<Cell, 12, 9>& grid);