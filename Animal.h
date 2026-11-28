#ifndef ANIMAL_H
#define ANIMAL_H

class Animal {
    public:
        int posXCurrent;
        int posYCurrent;
        int posXDest;
        int posYDest;

};
class Monkey : public Animal {
    public:
        Monkey() { // "the monkey who can just walk and not go in the water or cross the high mountains"
            
        }
};
class Bird : public Animal {
    public:
        Bird() { // "the bird that can fly over mountains but that cannot go in the desert"
            
        }
};
class Fish : public Animal {
    public:
        Fish() { // "the fish that must stay in the water"
            
        }
};
class Frog : public Animal {
    public:
        Frog() { // "the frog that can go everywhere except in the mountains and the desert."
            
        }

};






#endif