#include <iostream>
#include <string>
using namespace std;

struct Ability {
    virtual void useAbility() = 0;
    virtual ~Ability() {}
};

struct superStrong : public Ability {
    void useAbility() override {
        cout << "hulk smash\n";
    }
};

struct toughSkin : public Ability {
    void useAbility() override {
        cout << "Regenerates health quickly after damage!\n";
    }
};

class Hero {
protected:
    string name;
    Ability* abilities[5];
    int abilityCount;
public:
    Hero(string n) : name(n), abilityCount(0) {
        for (int i = 0; i < 5; i++) abilities[i] = nullptr;
    }

    void addAbility(Ability* a) {
        if (abilityCount < 5) {
            abilities[abilityCount++] = a;
        }
    }

    virtual void showHero() = 0;

    virtual ~Hero() {
        for (int i = 0; i < abilityCount; i++) {
            delete abilities[i];
        }
    }
};

class Hulk : public Hero {
public:
    Hulk() : Hero("Hulk") {
        addAbility(new superStrong());
        addAbility(new toughSkin());
    }

    void showHero() override {
        cout << name << "\n";
        for (int i = 0; i < abilityCount; i++) {
            abilities[i]->useAbility();
        }
        cout << "\n";
    }
};

int main() {
    Hero* hulk = new Hulk();
    hulk->showHero();
}