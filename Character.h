#ifndef CHARACTER_H
#define CHARACTER_H

class Character {
    public:
        int posXCurrent;
        int posYCurrent;
        int posXDest;
        int posYDest;

};
class Monkey : public Character {
    public:
        Monkey() { // "the monkey who can just walk and not go in the water or cross the high mountains"
            
        }
};
class Bird : public Character {
    public:
        Bird() { // "the bird that can fly over mountains but that cannot go in the desert"
            
        }
};
class Fish : public Character {
    public:
        Fish() { // "the fish that must stay in the water"
            
        }
};
class Frog : public Character {
    public:
        Frog() { // "the frog that can go everywhere except in the mountains and the desert."
            
        }

};






#endif