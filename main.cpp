#include <raylib.h>
#include <vector>
#include <iostream>

// Déclarations
//-------------------------------------------------------

void load();
void update();
void draw();
void unload();

bool collision(Rectangle a, Rectangle b);
void replacerBalle();
int coordBriqueVersIndex(int ligneBrique, int ColonneBrique);


const int LARGEUR_ECRAN = 800;
const int HAUTEUR_ECRAN = 450;


// Balle

const int TAILLE_BALLE = 30;
const int VITESSE_BALLE = 4;

int vitesseBalleX = VITESSE_BALLE;
int vitesseBalleY = -VITESSE_BALLE;

Rectangle balle{LARGEUR_ECRAN / 2, HAUTEUR_ECRAN / 2, TAILLE_BALLE, TAILLE_BALLE};


// Raquette

const int RAQUETTE_LARGEUR = 128;
const int RAQUETTE_HAUTEUR = 32;
const int RAQUETTE_X = LARGEUR_ECRAN / 2 - RAQUETTE_LARGEUR / 2;
const int RAQUETTE_Y = HAUTEUR_ECRAN - RAQUETTE_HAUTEUR;
const int VITESSE_RAQUETTE = 4;

Rectangle raquette{RAQUETTE_X, RAQUETTE_Y, RAQUETTE_LARGEUR, RAQUETTE_HAUTEUR};


// Pour les briques

struct Brique {
    Rectangle rect;
    bool visible = true;
};


const int BRIQUE_LARGEUR = 100;
const int BRIQUE_HAUTEUR = 32;
const float BRIQUE_X = BRIQUE_LARGEUR;
const float BRIQUE_Y = BRIQUE_HAUTEUR;
const int BRIQUES_LIGNES = 4;
const int BRIQUES_COLONNES = 8;
const int BRIQUE_SEPARATEUR = 3;


std::vector<Brique> briques {};

Sound briqueRebond;


// Game

const int VIES_DEPART = 3;
int nbVies = VIES_DEPART;
int etatJeu = 0;
int nbBriques = BRIQUES_COLONNES * BRIQUES_LIGNES;

// Affichage

std::string affichageVies = "Vies : ";
std::string messageFin;



// Code et définitions
//----------------------------------------------------------



int main() {


    for (int ligne = 0; ligne < BRIQUES_LIGNES; ++ligne) {
        for (int colonne = 0; colonne < BRIQUES_COLONNES; ++colonne) {
            Rectangle rect {BRIQUE_X * colonne, BRIQUE_Y * ligne, BRIQUE_LARGEUR - BRIQUE_SEPARATEUR, BRIQUE_HAUTEUR - BRIQUE_SEPARATEUR};
            Brique brique {rect};
            briques.push_back(brique);
        }
    }


    load();
    while (!WindowShouldClose()) {
        update();
        draw();
    }

    unload();
}




void load() {
    InitWindow(LARGEUR_ECRAN, HAUTEUR_ECRAN, "Breakout");
    SetTargetFPS(60);
    InitAudioDevice();

    briqueRebond = LoadSound("sounds/sonBrique.wav");
}


void update() {

    // Mouvements Balle

    balle.x += vitesseBalleX;
    balle.y += vitesseBalleY;

    // Collision Balle - Ecran

    if (balle.x + balle.width > LARGEUR_ECRAN) {
        vitesseBalleX = -vitesseBalleX;
        balle.x = LARGEUR_ECRAN - balle.width;
    }
    else if (balle.x < 0) {
        vitesseBalleX = -vitesseBalleX;
        balle.x = 0;
    }
    else if (balle.y < 0) {
        vitesseBalleY = -vitesseBalleY;
        balle.y = 0;
    }
    else if (balle.y + balle.height > HAUTEUR_ECRAN) {
        nbVies -= 1;
        if (nbVies <= 0) {
            etatJeu = 1;
        }
        replacerBalle();
    }

    // Mouvements Raquette
    if (IsKeyDown(KEY_Q))
        raquette.x -= VITESSE_RAQUETTE;
    else if (IsKeyDown(KEY_D)) {
        raquette.x += VITESSE_RAQUETTE;
    }

    if (raquette.x < 0) {
        raquette.x = 0;
    }
    else if (raquette.x + raquette.width > LARGEUR_ECRAN) {
        raquette.x = LARGEUR_ECRAN - raquette.width;
    }

    // Collisions Raquette - Balle
    if (collision(raquette, balle)) {
        balle.y = raquette.y - TAILLE_BALLE;
        vitesseBalleY = -vitesseBalleY;
    }

    // Collision Raquette - Briques
    int colonneBrique = (balle.x + TAILLE_BALLE / 2) / BRIQUE_LARGEUR;
    int ligneBrique = balle.y / BRIQUE_HAUTEUR;
    int briqueIndex = coordBriqueVersIndex(ligneBrique, colonneBrique);
    if (briqueIndex >= 0 && briqueIndex <= briques.size() - 1) {
        if (briques[briqueIndex].visible) {
            vitesseBalleY = -vitesseBalleY;
            briques[briqueIndex].visible = false;
            --nbBriques;
            if (nbBriques > 0)
                PlaySound(briqueRebond);
            else
                etatJeu = 2;
        }
    }

}

void draw() {
    BeginDrawing();
    ClearBackground(BLACK);

        // La balle
    if (etatJeu == 0) {
        DrawRectangleRec(balle, WHITE);

        // Le rectangle
        DrawRectangleRec(raquette, WHITE);

        // Les briques
        for (int i = 0; i < BRIQUES_LIGNES * BRIQUES_COLONNES; ++i) {
            if (briques[i].visible)
                DrawRectangleRec(briques[i].rect, WHITE);
        }

        DrawText(affichageVies.c_str(), LARGEUR_ECRAN / 2 - 150, HAUTEUR_ECRAN / 2 - 20, 30, WHITE);
        DrawText(std::to_string(nbVies).c_str(), LARGEUR_ECRAN / 2 - 50, HAUTEUR_ECRAN / 2 - 20, 30, WHITE);
    }
    else {
        if (etatJeu == 1) // Etat 1 = game over
            messageFin = "Game over";
        else // Etat 2 = Victoire
            messageFin = "Victoire";
        DrawText(messageFin.c_str(), LARGEUR_ECRAN / 2 - 50, HAUTEUR_ECRAN / 2, 30, WHITE);
    }


    EndDrawing();
}



void unload() {
    CloseWindow();
    UnloadSound(briqueRebond);
}



bool collision(Rectangle a, Rectangle b) {
    int xMinA = a.x;
    int xMaxA = a.x + a.width;
    int yMinA = a.y;
    int yMaxA = a.y + a.height;
    int xMinB = b.x;
    int xMaxB = b.x + b.width;
    int yMinB = b.y;
    int yMaxB = b.y + b.height;

    return !(xMinA > xMaxB || yMinA > yMaxB || xMaxA < xMinB || yMaxA < yMinB);

}


void replacerBalle() {
    balle.x = raquette.x + raquette.width / 2;
}

int coordBriqueVersIndex(int ligneBrique, int ColonneBrique) {
    return ligneBrique * BRIQUES_COLONNES + ColonneBrique;
}
