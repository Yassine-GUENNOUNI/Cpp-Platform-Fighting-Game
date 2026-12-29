#pragma once
#include "character.h"

class Attack{
public:
    std::vector<Vector> Hitbox; //Liste de pixels définis par rapport au centre du personnage
    int hitbox_size; // taille de la liste ci dessus
    int nb_step_animation;
    double start_up,active,ending; //framedata du coup
    double damage;
    double starting_frame; // On mettra un compteur de frame dans la partie
    Vector knockback_direction; //Vecteur unitaire
    double knockback_multiplier;
    Color col;
    bool IsHitting(Character hitter,Character getting_hit,int step_in_animation);
    void ApplyKnockback(Character& getting_hit);
    bool has_already_hit;
    void DisplayAttack(Character hitter);
};

class CompleteChar {
public:
    Character Char;
    Attack AttackList[4];//0: droite, 1:gauche,2:haut,3:bas
    Attack currentAttack; //Il s'agira de l'attaque correspondant à la dernière direction prise
    void LaunchAttack();
    void UpdateAttackState(CompleteChar& opponent);
    void DisplayAttack(int step_in_animation);
    CompleteChar(stage terrain0,Color c0,Color DJump0,int joueur0,
                 Image<AlphaColor> avatar_arret_droit0,
                 Image<AlphaColor> avatar_arret_gauche0,
                 Image<AlphaColor> avatar_attaque_droit0,
                 Image<AlphaColor> avatar_attaque_gauche0,
                 Image<AlphaColor> avatar_Droit_Dodging0,
                 Image<AlphaColor> avatar_Gauche_Dodging0,
                 Image<AlphaColor> avatar_mouvement_droit0[2],
                 Image<AlphaColor> avatar_mouvement_gauche0[2],
                 int last_direction_hori0);
};

double knockback_formula(double percent, double knockback_multiplier); //donne l'intensité du knockback selon les paramètres
//Fonction à déterminer d'après playtesting

//Attack init_forwards(Character hitter) { //créer une attaque vers l'avant
//    Attack forwards;
//    forwards.hitbox_size = 50;
//    for (int i=0; i<50;i++) {
//        Vector pos;
//        pos.set_y(0);
//        pos.set_x(char_w+i);
//        forwards.Hitbox.push_back(pos);
//    }
//    Vector dir;
//    dir.set_x(1);
//    dir.set_y(0);
//    dir.rotate(20); //angle de 20 degres
//    forwards.knockback_direction = dir;
//    forwards.knockback_multiplier=2;
//    forwards.start_up=5;
//    forwards.active = 20;
//    forwards.ending = 10;
//    forwards.damage = 75;
//    forwards.hitter = hitter;
//    forwards.starting_frame = 0;
//    forwards.has_already_hit = false;
//    return forwards;
//}
//
