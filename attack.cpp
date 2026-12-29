#include "attack.h"

/**
 * @brief Vérifie si une attaque touche un adversaire.
 *
 * Cette méthode teste si l'un des points de la hitbox de l'attaque,
 * à une frame donnée de l'animation, touche le personnage adverse.
 *
 * @param hitter Le personnage qui effectue l'attaque.
 * @param getting_hit Le personnage potentiellement touché.
 * @param step_in_animation Le numéro de la frame dans l'animation de l'attaque.
 *
 * @return true si la hitbox touche le personnage adverse et qu’il n’est pas invincible, false sinon.
 */

bool Attack::IsHitting(Character hitter,Character getting_hit,int step_in_animation){ //Renvoie un booléen représentant si une attaque de hitter touche ou non getting_hit
    double x1 = hitter.pos.get_x();
    double y1 = hitter.pos.get_y();
    bool is_hit = false;
    for (int i=0; i<hitbox_size;i++){
        double x = Hitbox[i+step_in_animation*hitbox_size].get_x();
        double y = Hitbox[i+step_in_animation*hitbox_size].get_y();
        is_hit = is_hit || getting_hit.IsInHitBox(x+x1,y+y1);
    }
    return (is_hit && (getting_hit.invincibilityFrame==0));
}


/**
 * @brief Affiche visuellement la hitbox de l'attaque en cours à une frame donnée.
 *
 * Cette méthode dessine un rectangle pour chaque point de la hitbox active à la frame
 * spécifiée. Elle est principalement utilisée pour le débogage afin de visualiser
 * l'étendue de l'attaque d'un personnage à un instant précis de l'animation.
 *
 * @param step_in_animation L'indice de la frame dans l'animation de l'attaque (0 pour le début, etc.).
 */

void CompleteChar::DisplayAttack(int step_in_animation){ //Remplis d'une case noire tout les points de la hitbox de l'attaque
    for (int i=0; i<currentAttack.hitbox_size;i++){
        double x1 = Char.pos.get_x()+currentAttack.Hitbox[i+step_in_animation*currentAttack.hitbox_size].get_x();
        double y1 = Char.pos.get_y()+currentAttack.Hitbox[i+step_in_animation*currentAttack.hitbox_size].get_y();
        fillRect(x1,y1,5,10,Char.col);
    }
}

/**
 * @brief Calcule la force d'éjection (knockback) subie par un personnage touché.
 *
 * Cette fonction retourne une vitesse d’éjection proportionnelle aux dégâts subis
 * par le personnage et à la puissance de l’attaque. Plus un personnage a un pourcentage
 * de dégâts élevé, plus il sera éjecté violemment lorsqu’il est touché.
 *
 * Le résultat est utilisé pour déterminer la vitesse initiale avec laquelle le personnage
 * est projeté après avoir été frappé.
 *
 * @param percent Le pourcentage de dégâts subis par le personnage.
 * @param knockback_multiplier Le coefficient de puissance de l'attaque.
 * @return La force d’éjection à appliquer.
 */
double knockback_formula(double percent, double knockback_multiplier){
    return 100*(1+ (percent)/100.0)*((1+ (percent)/100.0)) * knockback_multiplier; // à ajuster après playtest
}


/**
 * @brief Applique un knockback à un personnage touché.
 *
 * Cette fonction calcule la vitesse d’éjection en fonction des dégâts accumulés
 * et de la puissance de l’attaque, puis applique cette vitesse au personnage touché.
 * Elle met également à jour son pourcentage de dégâts en ajoutant la valeur de l’attaque.
 *
 * @param getting_hit Référence vers le personnage qui subit l’attaque.
 */

void Attack::ApplyKnockback(Character& getting_hit){
    double vitesse = knockback_formula(getting_hit.percent, knockback_multiplier);
    getting_hit.spd = knockback_direction*vitesse;
    getting_hit.percent = getting_hit.percent + damage;
}



/**
 * @brief Affiche la hitbox de l’attaque sous forme de petits points.
 *
 * Cette méthode dessine un point à l’écran pour chaque position de la hitbox
 * de l’attaque, en tenant compte de la position du personnage attaquant.
 * Elle est principalement utilisée pour tester ou visualiser la forme globale
 * de la hitbox d’une attaque.
 *
 * @param hitter Le personnage qui exécute l’attaque.
 */

void Attack::DisplayAttack(Character hitter){
    double x1 = hitter.pos.get_x();
    double y1 = hitter.pos.get_y();
    for (int i=0; i<hitbox_size;i++)
    {
       double x = Hitbox[i].get_x();
       double y = Hitbox[i].get_y();
       fillRect(x1+x,y1+y,1,1,col);
    }
}


/**
 * @brief Crée une attaque vide, sans effet.
 *
 * Utilisée comme valeur par défaut ou pour réinitialiser une attaque
 * une fois qu’elle est terminée ou annulée.
 *
 * @return Une instance d'attaque sans hitbox ni effet.
 */
Attack init_empty() { //ATTAQUE VIDE PAR DEFAUT (Je ne vois pas l'intérêt de cette fonction si ce n'est pour faire des tests)
    Attack empt;
    empt.hitbox_size = 0;
    Vector dir;
    dir.set_x(0);
    dir.set_y(0);
    empt.knockback_direction = dir;
    empt.knockback_multiplier=0;
    empt.start_up=0;
    empt.active = 0;
    empt.ending = 0;
    empt.damage = 0;
    empt.starting_frame = 0;
    empt.has_already_hit = false;
    return empt;
}


/**
 * @brief Crée une attaque vers l'avant (droite).
 *
 * L’attaque s’étend horizontalement devant le personnage.
 * Elle est active pendant 20 frames, avec une puissance modérée,
 * et applique un knockback orienté vers l’avant avec une légère inclinaison.
 *
 * @param col La couleur utilisée pour afficher la hitbox de l’attaque.
 * @return Une instance d'attaque orientée vers l'avant.
 */
Attack init_forwards(Color col) { //Créer une attaque vers l'avant
    Attack forwards;
    forwards.start_up=2;
    forwards.active = 20;
    forwards.ending = 10;
    forwards.damage = 50;
    forwards.hitbox_size = 60;
    for (int j=0;j<forwards.active;j++) {
       for (int i=0; i<forwards.hitbox_size;i++){
           Vector pos;
           pos.set_y(-15);
           pos.set_x(char_w+i+(j/6)*forwards.hitbox_size);
           forwards.Hitbox.push_back(pos);
       }
    }
    forwards.col = RED;
    Vector dir;
    dir.set_x(1);

    dir.set_y(0);
    forwards.knockback_direction = dir.rotate(35);
    forwards.knockback_multiplier=1.5;
    forwards.starting_frame = 0;
    forwards.has_already_hit = false;

    // On fera plus élaboré pour les attaques après !

    //dir.rotate(20); //angle de 20 degres
    return forwards;
}

/**
 * @brief Crée une attaque vers l’arrière (gauche).
 *
 * C’est une attaque courte mais très puissante, avec un knockback fort vers l’arrière.
 * La hitbox suit une forme légèrement courbée pour simuler un grand balayage.
 *
 * @param col La couleur utilisée pour afficher la hitbox de l’attaque.
 * @return Une instance d'attaque orientée vers l’arrière.
 */
Attack init_backwards(Color col) { //Créer une attaque vers l'avant
    Attack backwards;
    backwards.hitbox_size = 50;
    backwards.start_up=2;
    backwards.active = 10;
    backwards.ending = 10;
    backwards.damage = 155;
    for (int j=0; j<backwards.active; j++) {
       for (int i=0; i<backwards.hitbox_size;i++){
           Vector pos;
           pos.set_y(-15);
           pos.set_x(-char_h-i);
           Vector new_pos = pos.rotate(30*(1-2*(j/(backwards.active+1))));
           backwards.Hitbox.push_back(new_pos);
       }
    }
    backwards.col = RED;
    Vector dir;
    dir.set_x(-1);

    dir.set_y(0);
    dir.rotate(-35);
    backwards.knockback_direction = dir.rotate(-35);
    backwards.knockback_multiplier=2;
    backwards.starting_frame = 0;
    backwards.has_already_hit = false;

    // On fera plus élaboré pour les attaques après !
    //dir.rotate(20); //angle de 20 degres
    return backwards;
}


/**
 * @brief Crée une attaque orientée vers le haut.
 *
 * Idéale pour frapper un adversaire en hauteur, cette attaque
 * est active pendant 20 frames et applique un knockback vertical vers le haut.
 *
 * @param col La couleur utilisée pour afficher la hitbox de l’attaque.
 * @return Une instance d'attaque orientée vers le haut.
 */
Attack init_upwards(Color col) { //Créer une attaque vers l'avant
    Attack upwards;
    upwards.hitbox_size = 61;
    upwards.start_up=2;
    upwards.active = 20;
    upwards.ending = 10;
    upwards.damage = 25;
    for (int j=0; j<upwards.active;j++)
       for (int i=0; i<upwards.hitbox_size;i++){
        Vector pos;
        pos.set_y(0);
        pos.set_x(char_h*2 );
        Vector new_pos = pos.rotate(((j/7)*60 + i+1));

        upwards.Hitbox.push_back(new_pos);
    }
    upwards.col = RED;
    Vector dir;
    dir.set_x(0);

    dir.set_y(-1);
    upwards.knockback_direction = dir;
    upwards.knockback_multiplier=2;
    upwards.starting_frame = 0;
    upwards.has_already_hit = false;

    // On fera plus élaboré pour les attaques après !
    //dir.rotate(20); //angle de 20 degres
    return upwards;
}


/**
 * @brief Crée une attaque orientée vers le bas.
 *
 * Cette attaque puissante est conçue pour frapper un adversaire en dessous,
 * souvent utilisée en l’air. Elle inflige de lourds dégâts avec un knockback vertical descendant.
 *
 * @param col La couleur utilisée pour afficher la hitbox de l’attaque.
 * @return Une instance d'attaque orientée vers le bas.
 */
Attack init_downwards(Color col) { //Créer une attaque vers l'avant
    Attack downards;
    downards.hitbox_size = 50;
    downards.start_up=5;
    downards.active = 15;
    downards.ending = 20;
    downards.damage = 100;
    for (int j=0; j<downards.active;j++) {
        for (int i=0; i<downards.hitbox_size;i++){
            Vector pos;
            pos.set_y(char_h-((5*i)/(downards.hitbox_size-1))-5*j);
            pos.set_x(char_h*2*(1 -2*((2*i)/(downards.hitbox_size+1))));
            downards.Hitbox.push_back(pos);
        }
    }
    downards.col = RED;
    Vector dir;
    dir.set_x(0);

    dir.set_y(-1);
    downards.knockback_direction = dir;
    downards.knockback_multiplier=5;
    downards.starting_frame = 0;
    downards.has_already_hit = false;

    return downards;
}

// Initialise un personnage complet avec ses couleurs, sprites et direction.
// Attribue les images d’animation (mouvement, attaque, esquive) au personnage.
// Crée une attaque par défaut et configure les attaques dans chaque direction.
// Utilisé pour instancier un joueur avec toutes ses capacités en début de partie.

CompleteChar::CompleteChar(stage terrain0,Color c0,Color DJump0,int joueur0,
                           Image<AlphaColor> avatar_arret_droit0,
                           Image<AlphaColor> avatar_arret_gauche0,
                           Image<AlphaColor> avatar_attaque_droit0,
                           Image<AlphaColor> avatar_attaque_gauche0,
                           Image<AlphaColor> avatar_Droit_Dodging0,
                           Image<AlphaColor> avatar_Gauche_Dodging0,
                           Image<AlphaColor> avatar_mouvement_droit0[2],
                           Image<AlphaColor> avatar_mouvement_gauche0[2],
                           int last_direction_hori0) {
    Char = Character(terrain0, c0, DJump0,joueur0,
                     avatar_arret_droit0,
                     avatar_arret_gauche0,
                     avatar_attaque_droit0,
                     avatar_attaque_gauche0,
                     avatar_Droit_Dodging0,
                     avatar_Gauche_Dodging0,
                     avatar_mouvement_droit0,
                     avatar_mouvement_gauche0, last_direction_hori0);
    currentAttack = init_forwards(RED);
    // On initialise les autres attaques comme ça juste pour faire notre test
    // Pour rappel, 0: droite, 1:gauche,2:haut,3:bas
    AttackList[0] = init_forwards(RED);
    AttackList[1] = init_backwards(RED);
    AttackList[2] = init_upwards(RED);
    AttackList[3] = init_downwards(RED);
}



/**
 * @brief Met à jour l’état de l’attaque du personnage.
 *
 * Cette méthode vérifie si l’attaque en cours est dans sa phase active,
 * teste la collision avec l’adversaire, applique les effets (dégâts, knockback),
 * et réinitialise l’attaque si elle est terminée.
 *
 * @param opponent Le personnage adverse à tester et affecter en cas de coup.
 */
void CompleteChar::UpdateAttackState(CompleteChar& opponent){ //Met à jour l'état d'une attaque

    if (Char.frameInHitStun - (currentAttack.active+currentAttack.ending) <=0 && Char.frameInHitStun - currentAttack.ending>0 ) {
        //1ere condition : Si elle est vérifiée alors les frames de startup sont passées
        //2eme condition : Si elle est vérifiée alors on est soit en startup soit en ending de l'attaque
        //Intersection des 2 conditions : On est dans la frame active
        double current_step = (currentAttack.active+currentAttack.ending-Char.frameInHitStun);
        bool Hit = currentAttack.IsHitting(Char,opponent.Char,current_step);
        DisplayAttack(current_step);
        std::cout<<currentAttack.has_already_hit<< " ";
        if (Hit && not currentAttack.has_already_hit) {
            // Si l'attaque touche notre adversaire et que les dégats ne sont pas encore appliqués une fois
            currentAttack.has_already_hit = true;
            opponent.Char.frameInHitStun=20;
            currentAttack.ApplyKnockback(opponent.Char);
            opponent.currentAttack=init_empty();
        }
    }
    if (Char.frameInHitStun == 0) {
        currentAttack = init_empty();
    }
}

/**
 * @brief Lance une attaque dans la dernière direction utilisée.
 *
 * Si le personnage n’est pas en état de stun, cette fonction sélectionne
 * l’attaque appropriée selon la dernière direction (droite, gauche, haut, bas),
 * initialise sa durée totale (startup + active + ending), et l’assigne comme attaque en cours.
 */
void CompleteChar::LaunchAttack(){
    if (Char.frameInHitStun == 0){
        //currentAttack=AttackList[Char.last_direction];
        Attack att = AttackList[Char.last_direction];
        Char.frameInHitStun = att.start_up + att.active + att.ending;
        currentAttack = att;
        //DisplayAttack();
    }
}

