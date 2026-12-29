#pragma once
#include "stage.h"
#include "vector.h"

const int nb_life = 3;
const int char_w = 5;
const int char_h = 30;

class Character {
public:
    double player; //1 or 2
    Vector pos;
    Vector spd;
    Vector acc;
    Color col;
    Color postDJump; // couleur après double saut
    int frameCountMovement=4;
    Image<AlphaColor> avatar_mouvement_droit[2];
    Image<AlphaColor> avatar_mouvement_gauche[2];
    Image<AlphaColor> avatar_arret_droit;
    Image<AlphaColor> avatar_arret_gauche;
    Image<AlphaColor> avatar_attaque_droit;
    Image<AlphaColor> avatar_attaque_gauche;
    Image<AlphaColor> avatar_Gauche_Dodging;
    Image<AlphaColor> avatar_Droit_Dodging;
    int lastFootAvatar ; //vaut 0 et 1 pour indiquer quel est le dernier pied utilisé
    int last_direction_hori;
    int last_direction; //0: droite, 1:gauche,2:haut,3:bas
    double percent;
    int stocks; //Nombre de vie
    int NumberOfJump;
    double frameSinceJump;
    double frameInHitStun;//De base à 0, s'initialise lorsqu'il recoit un coup = temps où on ne peut pas agir
    double invincibilityFrame;
    double frameSinceDodge;
    void Dodge();
    void Display(int IsAttacking);
    void UpdateMovement(stage terrain, double dx, double dy,double multiplier);
    bool IsGrounded(stage terrain);
    bool IsUnder(stage terrain);
    int IsMoving ;// Vaut -1 pour l'avatar gauche,Vaut 0 pour l'avatar à l'arrêt, vaut 1 pour l'avatar droit
    Character();
    Character(stage terrain0,Color c0,Color DJump0,int joueur0,
              Image<AlphaColor> avatar_arret_droit0,
              Image<AlphaColor> avatar_arret_gauche0,
              Image<AlphaColor> avatar_attaque_droit0,
              Image<AlphaColor> avatar_attaque_gauche0,
              Image<AlphaColor> avatar_Droit_Dodging0,
              Image<AlphaColor> avatar_Gauche_Dodging0,
              Image<AlphaColor> avatar_mouvement_droit0[2],
              Image<AlphaColor> avatar_mouvement_gauche0[2],
              int last_direction_hori0);
    bool IsInHitBox(double x, double y); //Renvoie si u( point (x,y) est dans la hitbox du personnage.
    void displayLifePercentage(); //Affiche le pourcentage de knockback qui s'applique
    void displayRemainingLives(); //Affiche le pourcentage de vie restant
    bool IsOutOfBounds();         //Detecte si on est hors de l'écran ( perte de vie )
    void Respawn(stage terrain);

};


