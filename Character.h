#ifndef CHARACTER_H
#define CHARACTER_H

class Character {
    public:
        int posXCurrent;
        int posYCurrent;
        int posXDest;
        int posYDest;
        Character(int posX, int posY) {
            posXCurrent = posX;
            posYCurrent = posY;
        }
        Character();
};

#endif