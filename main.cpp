// Imagine++ project
// Project:  Tp1_Supplement
// Author: MWA et ANA

#include "stage.h"
#include "character.h"
#include "attack.h"

void keyboard(int& dx1, int& dy1, int& dx2, int& dy2, int& is_attacking1,int& is_attacking2, int& is_dodging1, int& is_dodging2) {
    // joueur 1 : ZQSD, joueur 2 : OKLM
    static bool up1=false,down1 = false,left1=false,right1=false, attack1=false, dodging1 = false;
    static bool up2=false,down2 = false,left2=false,right2=false, attack2=false, dodging2 = false;
    Event e;
    do {
        getEvent(0,e);
        if(e.type==EVT_KEY_ON || e.type==EVT_KEY_OFF) {
            bool push=(e.type==EVT_KEY_ON);
            switch (e.key) {
            case 's': case 'S':
                down1=push;
                break;
            case 'd': case 'D':
                right1=push;
                break;
            case 'z': case 'Z':
                up1=push;
                break;
            case 'q': case 'Q':
                left1=push;
                break;
            case 'l': case 'L':
                down2=push;
                break;
            case 'm': case 'M':
                right2=push;
                break;
            case 'o': case 'O':
                up2=push;
                break;
            case 'k': case 'K':
                left2=push;
                break;
            case 'a': case 'A':
                attack1 = push;
                break;
            case 'p': case 'P':
                attack2 = push;
                break;
            case 'e': case 'E':
                dodging1 = push;
                break;
            case 'i': case 'I':
                dodging2 = push;
                break;
            }
        }
    } while(e.type!=EVT_NONE);
    dx1=(left1?-1:(right1?1:0));
    dy1=(up1?-1:(down1?1:0));
    dx2=(left2?-1:(right2?1:0));
    dy2=(up2?-1:(down2?1:0));
    is_attacking1 =(attack1?1:0);
    is_attacking2 =(attack2?1:0);
    is_dodging1 =(dodging1?1:0);
    is_dodging2 =(dodging2?1:0);
}

int getLastDirection(int dx,int dy){//0: droite, 1:gauche,2:haut,3:bas
    if (dx!=0){
        return (1-dx)/2;
    }
    else{
        return 3*(1+dy)/2+(1-dy);
    }
}


/**
 * @brief Fonction principale du jeu.
 *
 * @details
 * Cette fonction initialise tous les éléments du jeu :
 * - Chargement des sprites des personnages (marche, attaque, esquive, etc.).
 * - Initialisation du terrain et de ses limites.
 * - Création des deux joueurs avec toutes leurs données.
 * - Boucle de jeu continue : gestion des entrées clavier, mise à jour des états des joueurs, affichage.
 * - Gestion des conditions de victoire (perte de toutes les vies).
 *
 * @return int 0 à la fin de l'exécution.
 *
 * @note Cette fonction appelle toutes les briques du moteur du jeu (affichage, mouvements, collisions, attaques...).
 */
int main(){   // DEFINITION DES ATTAQUES DE BASES

    Image<AlphaColor> avatar_TREX_arret_droit;
    load(avatar_TREX_arret_droit,srcPath("TREX_Droit.png"));
    createMaskFromColor(avatar_TREX_arret_droit,WHITE);

    Image<AlphaColor> avatar_TREX_arret_gauche;
    load(avatar_TREX_arret_gauche,srcPath("TREX_Gauche.png"));
    createMaskFromColor(avatar_TREX_arret_gauche,WHITE);

    Image<AlphaColor> avatar_TREX_mouvement_gauche1;
    load(avatar_TREX_mouvement_gauche1,srcPath("TREX_Mouvement_Gauche.png"));
    createMaskFromColor(avatar_TREX_mouvement_gauche1,WHITE);

    Image<AlphaColor> avatar_TREX_mouvement_droit1;
    load(avatar_TREX_mouvement_droit1,srcPath("TREX_Mouvement_Droit.png"));
    createMaskFromColor(avatar_TREX_mouvement_droit1,WHITE);

    Image<AlphaColor> avatar_TREX_mouvement_gauche2;
    load(avatar_TREX_mouvement_gauche2,srcPath("TREX_Mouvement_Gauche2.png"));
    createMaskFromColor(avatar_TREX_mouvement_gauche2,WHITE);

    Image<AlphaColor> avatar_TREX_mouvement_droit2;
    load(avatar_TREX_mouvement_droit2,srcPath("TREX_Mouvement_Droit2.png"));
    createMaskFromColor(avatar_TREX_mouvement_droit2,WHITE);

    Image<AlphaColor> avatar_TREX_attaque_droit;
    load(avatar_TREX_attaque_droit,srcPath("TREX_Attaque_Droit.png"));
    createMaskFromColor(avatar_TREX_attaque_droit,WHITE);

    Image<AlphaColor> avatar_TREX_attaque_gauche;
    load(avatar_TREX_attaque_gauche,srcPath("TREX_Attaque_Gauche.png"));
    createMaskFromColor(avatar_TREX_attaque_gauche,WHITE);

    Image<AlphaColor> avatar_TREX_Gauche_Dodging;
    load(avatar_TREX_Gauche_Dodging,srcPath("TREX_Gauche_Dodging.png"));
    createMaskFromColor(avatar_TREX_Gauche_Dodging,WHITE);

    Image<AlphaColor> avatar_TREX_Droit_Dodging;
    load(avatar_TREX_Droit_Dodging,srcPath("TREX_Droit_Dodging.png"));
    createMaskFromColor(avatar_TREX_Droit_Dodging,WHITE);



    Image<AlphaColor> avatar_mouvement_droit[2]={avatar_TREX_mouvement_droit1,avatar_TREX_mouvement_droit2};
    Image<AlphaColor> avatar_mouvement_gauche[2]={avatar_TREX_mouvement_gauche1,avatar_TREX_mouvement_gauche2};


    // DEFINITION DU TERRAIN DE BASE ET SON AFFICHAGE
    stage terrain;
    terrain.xmoins=width*1/4.0;
    terrain.xplus=width*3/4.0;
    terrain.ymoins=height*1/2.0;
    terrain.yplus=height*5/8.0;
    terrain.colorStage=GREEN;
    terrain.colorBackground=WHITE;

    openWindow(width,height);
    //terrain.DisplayBackground();
    terrain.DisplayStage();

    // DEFINITION DES JOUEURS ET DE LEURS DONNEES RELATIVES
    CompleteChar player1(terrain,YELLOW,RED,1,
                         avatar_TREX_arret_droit,
                         avatar_TREX_arret_gauche,
                         avatar_TREX_attaque_droit,
                         avatar_TREX_attaque_gauche,
                         avatar_TREX_Droit_Dodging,
                         avatar_TREX_Gauche_Dodging,
                         avatar_mouvement_droit,
                         avatar_mouvement_gauche,-1);
    CompleteChar player2(terrain,RED,BLACK,2,
                         avatar_TREX_arret_droit,
                         avatar_TREX_arret_gauche,
                         avatar_TREX_attaque_droit,
                         avatar_TREX_attaque_gauche,
                         avatar_TREX_Droit_Dodging,
                         avatar_TREX_Gauche_Dodging,
                         avatar_mouvement_droit,
                         avatar_mouvement_gauche,-1);
    int dy1;
    int dy2;
    int is_attacking1 = 0;
    int is_attacking2 = 0;
    int is_dodging1 = 0;
    int is_dodging2 = 0;
    // BOUCLE PRINCIPALE
    while(true) {
        noRefreshBegin();
        milliSleep(3);
        //Affichage
        //is_attacking1 = 0;
        //is_attacking2 = 0;
        terrain.DisplayBackground();
        terrain.DisplayStage();
        player1.Char.displayLifePercentage();
        player2.Char.displayLifePercentage();
        player1.Char.displayRemainingLives();
        player2.Char.displayRemainingLives();

        //Gestion du clavier
        keyboard(player1.Char.IsMoving,dy1,player2.Char.IsMoving,dy2,is_attacking1,is_attacking2,is_dodging1,is_dodging2);
        player1.Char.Display(is_attacking1);
        player2.Char.Display(is_attacking2);
        player1.Char.UpdateMovement(terrain,2.5*player1.Char.IsMoving,dy1,100);
        player2.Char.UpdateMovement(terrain,2.5*player2.Char.IsMoving,dy2,100);
        //player1.UpdateAttackState(player2);
        //player2.UpdateAttackState(player1);
        //cout<<is_attacking1<<" "<<is_attacking2<<" "<<player1.Char.frameInHitStun <<" "<<player2.Char.frameInHitStun <<endl;
        if (is_dodging1 && player1.Char.frameInHitStun == 0 && player1.Char.frameSinceDodge>=60) {
            player1.Char.Dodge();
        }
        if (is_dodging2 && player2.Char.frameInHitStun == 0 && player2.Char.frameSinceDodge>=60) {
            player2.Char.Dodge();
        }

        if (is_attacking1){
            player1.LaunchAttack();

        }
        player1.UpdateAttackState(player2);
        if (is_attacking2){
            player2.LaunchAttack();
        }
        player2.UpdateAttackState(player1);
        if (player1.Char.IsMoving!=0 ){
            player1.Char.last_direction_hori=player1.Char.IsMoving;
        }
        if (player2.Char.IsMoving!=0 ){
            player2.Char.last_direction_hori=player2.Char.IsMoving;
        }


        if (player1.Char.IsMoving!=0 or dy1!=0){
            player1.Char.last_direction=getLastDirection(player1.Char.IsMoving,dy1);
        }
        if (player2.Char.IsMoving!=0 or dy2!=0){
            player2.Char.last_direction=getLastDirection(player2.Char.IsMoving,dy2);
        }
        drawString(width/8,(7*height)/8,"controls : Player 1 = ZQSD, Player 2 = OKLM",BLACK);
        noRefreshEnd();
        if (player1.Char.IsOutOfBounds()) {
            player1.Char.Respawn(terrain);
            if (player1.Char.stocks == 0) {
                break;
            }
        }
        if (player2.Char.IsOutOfBounds()) {
            player2.Char.Respawn(terrain);
            if (player2.Char.stocks == 0) {
                break;
            }
        }
    }
    endGraphics();
    return 0;
}



