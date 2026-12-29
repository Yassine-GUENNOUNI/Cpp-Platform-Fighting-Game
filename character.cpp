#include "character.h"


/**
 * @brief Copie le contenu d’un tableau dans un autre.
 *
 * @param T Tableau source.
 * @param copy Tableau destination.
 */
void array_copy(int T[2*char_h*2*char_h],int copy[2*char_h*2*char_h]){
    for (int ligne=0;ligne<(2*char_h)*(2*char_h);++ligne)
    {
        copy[ligne]=T[ligne];

    }
}


/**
 * @brief Affiche le personnage avec le sprite correspondant à son état.
 *
 * @param IsAttacking Indique si le personnage est en train d’attaquer.
 */
void Character::Display(int IsAttacking){
    double x = pos.get_x();
    double y = pos.get_y();


    // Si le personnage est invincible, afficher le sprite d’esquive
    if(invincibilityFrame!=0){
        if (last_direction_hori==1){
            display(avatar_Droit_Dodging,x-char_h,y-char_h);
        }
        else{
            display(avatar_Gauche_Dodging,x-char_h,y-char_h);
        }

    }
    else{
        // Si le personnage n’attaque pas
        if (IsAttacking==0){
            // Sprite de marche (alternance des pieds pour l’animation)
            if (last_direction_hori==1 and IsMoving==1){
                //cout<<"Oui"<<endl;
                cout<<"last_direction"<<" "<<lastFootAvatar<<endl;
                display(avatar_mouvement_droit[lastFootAvatar],x-char_h,y-char_h);
            }
            if (last_direction_hori==-1 and IsMoving==-1){
                //cout<<"yes sir2"<<endl;
                display(avatar_mouvement_gauche[lastFootAvatar],x-char_h,y-char_h);
            }
            // Animation de marche : changement de pied
            if (IsMoving!=0 and frameCountMovement!=0){
                frameCountMovement--;
            }
            if (IsMoving!=0 and frameCountMovement==0){
                frameCountMovement=4;
                lastFootAvatar=1-lastFootAvatar;
            }
            // Sprite statique (à l’arrêt)
            if (last_direction_hori==1 and IsMoving==0){
                //cout<<"yes sir3"<<endl;
                display(avatar_arret_droit,x-char_h,y-char_h);
            }
            if (last_direction_hori==-1 and IsMoving==0){
                //cout<<"yes sir4"<<endl;
                display(avatar_arret_gauche,x-char_h,y-char_h);
            }
        }

    else {
         // Sprite d’attaque
        if (last_direction_hori==-1){
            display(avatar_attaque_gauche,x-char_h,y-char_h);
        }
        if (last_direction_hori==1){
            display(avatar_attaque_droit,x-char_h,y-char_h);
        }
    }
}
}





/**
 * @brief Vérifie si le personnage est en contact avec le sol.
 *
 * @param terrain Terrain du jeu utilisé pour la détection de collision.
 * @return true si le bas du personnage touche le terrain, false sinon.
 */
bool Character::IsGrounded(stage terrain){
    double x = pos.get_x();
    double y = pos.get_y();
    return (x+char_w>=terrain.xmoins && x-char_w<=terrain.xplus && y+char_h>=terrain.ymoins && y+char_h<=terrain.yplus);
}

/**
 * @brief Vérifie si le personnage touche le plafond du terrain.
 *
 * @param terrain Terrain du jeu utilisé pour la détection de collision.
 * @return true si la tête du personnage entre en collision avec le haut du terrain, false sinon.
 */
bool Character::IsUnder(stage terrain){
    double x = pos.get_x();
    double y = pos.get_y();
    return (x+char_w>=terrain.xmoins && x-char_w<=terrain.xplus && y-char_h>=terrain.yplus);
}

/**
 * @brief Met à jour le mouvement du personnage (déplacement, saut, chute, gravité...).
 *
 * Cette fonction prend en compte l’entrée du joueur, la gravité, la gestion des sauts,
 * les collisions avec le sol ou le plafond, les vitesses maximales, le hitstun et l’esquive.
 *
 * @param terrain Terrain utilisé pour détecter les collisions.
 * @param dx Mouvement horizontal voulu par le joueur (-1, 0 ou 1).
 * @param dy Mouvement vertical voulu par le joueur (-1 pour sauter, 1 pour descente rapide).
 * @param multiplier Facteur multiplicatif appliqué à certaines forces (ex: boost de vitesse).
 */
void Character::UpdateMovement(stage terrain, double dx, double dy,double multiplier){
    Vector ImputSpd;
    if (frameInHitStun==0){ //Tu peux seulement agir si tu n'est pas en hitstun
        ImputSpd.set_x(dx);
    }
    else {
        ImputSpd.set_x(0);
    }
    ImputSpd.set_y(0);
    double fast_fall = 0;
    if (dy==1 and frameInHitStun==0) { // Si on appuie vers le bas en étant en l'air ( et pas stun ), on descend plus vite
        fast_fall = dy;
    }
    Vector g;
    g.set_x(0);
    g.set_y(gravite);                  // On définit la gravité puis on met à jour les variables de mouvement
    pos = pos + (spd)*dt;
    Vector new_spd = spd + ImputSpd*10+ acc*dt;
    if (not (abs(new_spd.get_x())<max_spd|| frameInHitStun >0)) {
        new_spd = (new_spd/new_spd.norm())*max_spd;
    }
    spd = new_spd;
    acc = g*(1+2*fast_fall) - spd*frottement;
    frameSinceJump+=1;
    frameSinceDodge+=1;
    if (dy==-1 and frameInHitStun==0){ // Jump/doubleJump
        if ((NumberOfJump>0 || IsGrounded(terrain))&& frameSinceJump>=20) { // Double saut au moins 20 frames après le premier
            spd.set_y(-200);
            acc.set_y(0);
            frameSinceJump=0;
            if (NumberOfJump<3){ // Deuxième/troisème saut plus haut
                spd.set_y(spd.get_y()-200*(3-NumberOfJump));
            }
            NumberOfJump-=1;
        }
    }
    else { //Si on essaie pas de sauter
        if (IsGrounded(terrain)) {
            spd.set_y(0);
            pos.set_y(terrain.ymoins-char_h);
            NumberOfJump=3; //On ré-initialise les sauts
        }
        else {
            if (NumberOfJump == 3) {
                NumberOfJump = NumberOfJump -1;
            }
        }
        if (IsUnder(terrain)){ // Tu te manges le plafond.
            if (spd.get_y() < 0){
                spd.set_y(0);
                pos.set_y(terrain.yplus+char_h);
            }
        }
    }
    if (frameInHitStun!=0){
        //std::cout<<"ça marche ";
        frameInHitStun -=1;
    }
    if (invincibilityFrame!=0){
        //std::cout<<"ça marche ";
        invincibilityFrame -=1;
        if (invincibilityFrame==0) { //
            frameInHitStun = 15; //Pour punir les esqsuives intensives
        }
    }
}


/**
 * @brief Constructeur principal d’un personnage avec paramètres personnalisés.
 *
 * Initialise les propriétés physiques et visuelles du personnage à partir du terrain
 * et des ressources graphiques (sprites).
 *
 * @param terrain0 Terrain sur lequel le personnage est placé.
 * @param c0 Couleur principale du personnage.
 * @param DJump0 Couleur du double saut.
 * @param joueur0 Numéro du joueur (1 ou 2).
 * @param avatar_arret_droit0 Sprite à l'arrêt vers la droite.
 * @param avatar_arret_gauche0 Sprite à l'arrêt vers la gauche.
 * @param avatar_attaque_droit0 Sprite d'attaque vers la droite.
 * @param avatar_attaque_gauche0 Sprite d'attaque vers la gauche.
 * @param avatar_Droit_Dodging0 Sprite d'esquive vers la droite.
 * @param avatar_Gauche_Dodging0 Sprite d'esquive vers la gauche.
 * @param avatar_mouvement_droit0 Sprites d'animation de marche vers la droite.
 * @param avatar_mouvement_gauche0 Sprites d'animation de marche vers la gauche.
 * @param last_direction_hori0 Direction horizontale initiale (1 ou -1).
 */
Character::Character(stage terrain0,Color c0,Color DJump0,int joueur0,
                     Image<AlphaColor> avatar_arret_droit0,
                     Image<AlphaColor> avatar_arret_gauche0,
                     Image<AlphaColor> avatar_attaque_droit0,
                     Image<AlphaColor> avatar_attaque_gauche0,
                     Image<AlphaColor> avatar_Droit_Dodging0,
                     Image<AlphaColor> avatar_Gauche_Dodging0,
                     Image<AlphaColor> avatar_mouvement_droit0[2],
                     Image<AlphaColor> avatar_mouvement_gauche0[2],
                     int last_direction_hori0){ // Initialise les personnages
    Vector init_pos;
    player = joueur0;
    init_pos.set_x((terrain0.xmoins)*((3-player)/3) + (terrain0.xplus)*(player)/3);
    init_pos.set_y(terrain0.ymoins);
    pos = init_pos;
    spd.set_x(0);
    spd.set_y(0);
    acc.set_x(0);
    acc.set_y(0);
    frameSinceJump=20;
    NumberOfJump=3;
    IsMoving=1;
    percent=0;
    frameInHitStun=0;
    col=c0;
    postDJump = DJump0;
    percent=0/2.0;
    stocks=3;
    last_direction_hori=last_direction_hori0;
    last_direction = 0;
    lastFootAvatar=0;
    invincibilityFrame=3;

    avatar_arret_droit=avatar_arret_droit0;
    avatar_arret_gauche=avatar_arret_gauche0;
    avatar_attaque_droit=avatar_attaque_droit0;
    avatar_attaque_gauche=avatar_attaque_gauche0;
    avatar_Droit_Dodging=avatar_Droit_Dodging0;
    avatar_Gauche_Dodging=avatar_Gauche_Dodging0;
    avatar_mouvement_droit[0]=avatar_mouvement_droit0[0];
    avatar_mouvement_droit[1]=avatar_mouvement_droit0[1];
    avatar_mouvement_gauche[0]=avatar_mouvement_gauche0[0];
    avatar_mouvement_gauche[1]=avatar_mouvement_gauche0[1];
}

/**
 * @brief Constructeur par défaut du personnage.
 *
 * Initialise le personnage avec des valeurs neutres et des sprites vides.
 */
Character::Character(){
    player = 0;
    Vector init_pos;
    init_pos.set_x(0);
    init_pos.set_y(0);
    pos = init_pos;
    spd.set_x(0);
    spd.set_y(0);
    acc.set_x(0);
    acc.set_y(0);
    frameSinceJump=20;
    NumberOfJump=3;
    percent=0;
    frameInHitStun=30;
    col=RED;
    postDJump = BLUE;
    percent=1/2.0;
    stocks=3;
    last_direction_hori=1;
    last_direction = 0;
    lastFootAvatar=1;
}

/**
 * @brief Détermine si un point donné est à l’intérieur de la hitbox du personnage.
 *
 * @param x Coordonnée x du point à tester.
 * @param y Coordonnée y du point à tester.
 * @return true si le point est à l’intérieur du rectangle du corps du personnage, false sinon.
 */
bool Character::IsInHitBox(double x, double y){// Renvoie un bool qui vaut true ssi le pixel (x,y) est dans le corps du perso
    double dx = x - pos.get_x();
    double dy = y - pos.get_y();
    return (abs(dx)<=char_w && abs(dy)<=char_h);
}

/**
 * @brief Affiche la barre de pourcentage des dégâts subis par le personnage.
 */
void Character::displayLifePercentage(){
    fillRect(width*(5*(player-1)+(2-player))/8.0,50,300,50,col);
    fillRect(width*(5*(player-1)+(2-player))/8.0+5,50+5,percent*90/1000,40,RED);
    drawString(width*(5*(player-1)+(2-player))/8.0+5,80,to_string(percent),BLACK);
}

/**
 * @brief Affiche le nombre de vies restantes du personnage sous forme de barres rouges.
 */
void Character::displayRemainingLives(){
    for (int index=0;index<stocks;++index){
        fillRect(width*(5*(player-1)+(2-player))/8.0+index*(90+15),105,90,20,RED);
    }
    for (int index=stocks;index<3;++index){
        fillRect(width*(5*(player-1)+(2-player))/8.0+index*(90+15),105,90,20,BLACK);
    }
}

/**
 * @brief Vérifie si le personnage est sorti de l'écran (perte d’une vie).
 *
 * @return true si le personnage est hors des limites de l'écran, false sinon.
 */
bool Character::IsOutOfBounds(){ // détecte si le personnage est hors de l'écran
    double x= pos.get_x();
    double y = pos.get_y();
    return (x + char_w < 0 || x-char_w > width || y+char_h<0 || y-char_h>height );
}

/**
 * @brief Fait réapparaître le personnage si il lui reste des vies.
 *
 * Réinitialise sa position et ses attributs de base. Si plus de vie,
 * affiche un message de victoire pour l’autre joueur.
 *
 * @param terrain Terrain utilisé pour positionner le personnage au bon endroit.
 */
void Character::Respawn(stage terrain){ //Fait réapparaitre un joueur si il a assez de vie, sinon la fonction termine la partie
    stocks = stocks - 1;
    if (stocks>0) {
        pos.set_x((terrain.xmoins)*((3-player)/3) + (terrain.xplus)*(player)/3);
        pos.set_y(terrain.ymoins);
        percent = 0;
        invincibilityFrame = 30;
        spd.set_x(0);
        spd.set_y(0);
    }
    else {
        displayRemainingLives();
        if (player == 1) {
            drawString((8*width)/20,(height)/3,"PLAYER 2 WINS",RED,30);
        }
        else {
            drawString((8*width)/20,(height)/3,"PLAYER 1 WINS",RED,30);
        }
    }
}

/**
 * @brief Active une esquive : le personnage devient temporairement invincible.
 */
void Character::Dodge() {
    invincibilityFrame = 40;
}
