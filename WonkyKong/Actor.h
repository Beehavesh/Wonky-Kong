#ifndef ACTOR_H_
#define ACTOR_H_

#include "GraphObject.h"
#include "GameWorld.h"
#include "GameConstants.h"

class StudentWorld;

class Actor : public GraphObject {
public:
	Actor(int imageID, int startX, int startY, int dir, StudentWorld* sw) 
		: GraphObject(imageID, startX, startY, dir, 1.0), Room(sw), Living(true) {}

	void virtual doSomething() = 0;

	bool isAlive() { return Living; }

	bool setDead() { if (isAlive()) { Living = false; return true; } else return false; }

	StudentWorld* getWorld() const {return Room;}
	
	// Generate a random horizontal direction
	int HorizontalDirection();

	// Reverse the actor's left/right direction
	void reverseHorizontalDirection();

	// Cause this Actor to be attacked
	virtual void beAttacked() { return; }

	// Can the player jump while on this?
	virtual bool isSurface() const { return false; }

	// Can another actor be at the same location as this one?
	virtual bool isImpassable() const { return false; }

	// Does this actor enable another actor to move up and down?
	virtual bool isClimbable() const { return false; }

	// Does this actor burn barrels?
	virtual bool isBarrelBurner() const { return false; }

private:
	StudentWorld* Room;
	bool Living;
};

class Player : public Actor {
public:
	Player(int startX, int startY, StudentWorld* sw)
		: Actor(IID_PLAYER, startX, startY, 0, sw), m_burps(0), isJumping(0), isFrozen(0) {}
	virtual void doSomething();
	virtual void beAttacked();
	virtual void beFrozen() { isFrozen = 50; }
	void addBurps() { m_burps += 5; }
	int numBurps() const { return m_burps; }
private:
	int m_burps;
	int isJumping; // 0 = not jumping, 1 = step 1 of jump sequence, etc..
	int isFrozen;
};

class Enemy : public Actor {
public:
	Enemy(int imageID, int startX, int startY, int dir, StudentWorld* sw)
		: Actor(imageID, startX, startY, dir, sw), tick_counter(0) {}
	virtual void doSomething() { return;}
	virtual void beAttacked();
	void moveHorizontal();
	int ticker() const { return tick_counter; }
	void reset() { tick_counter = 0; }
	void tick() { tick_counter++; }
private:
	int tick_counter;
};

class Goodie : public Actor {
public:
	Goodie(int imageID, int startX, int startY, int value, StudentWorld* sw)
		: Actor(imageID, startX, startY, -1, sw), score_amount(value) {}
	virtual void doSomething();

private:
	int score_amount;
};

class Surface : public Actor {
public:
	Surface(int imageID, int startX, int startY, StudentWorld* sw)
		: Actor(imageID, startX, startY, -1, sw) {
	}
	virtual void doSomething() { return; }
	virtual bool isSurface() const { return true; }
};


class Kong : public Enemy {
public:
	Kong(int startX, int startY, int dir, StudentWorld* sw)
		: Enemy(IID_KONG, startX, startY, dir, sw), fleeing(false) {
	} //fix direction
	virtual void doSomething();
	virtual void beAttacked() { return; }
private:
	bool fleeing;
};

class Fireball : public Enemy {
public:
	Fireball(int startX, int startY, StudentWorld* sw)
		: Enemy(IID_FIREBALL, startX, startY, HorizontalDirection(), sw), isClimbingUp(false), isClimbingDown(false) { }
	virtual void doSomething();
	virtual void beAttacked();

private:
	bool isClimbingUp;
	bool isClimbingDown;
};

class Koopa : public Enemy {
public:
	Koopa(int startX, int startY, StudentWorld* sw)
		: Enemy(IID_KOOPA, startX, startY, 0, sw), cooldown(0) {}
	virtual void doSomething();
	virtual void beAttacked();

private:
	int cooldown;
};

class Barrel : public Enemy {
public:
	Barrel(int startX, int startY, int dir, StudentWorld* sw)
		: Enemy(IID_BARREL, startX, startY, dir, sw) {}
	virtual void doSomething();
	virtual void beAttacked();
};

class Floor : public Surface {
public:
	Floor(int startX, int startY, StudentWorld* sw)
		: Surface(IID_FLOOR, startX, startY, sw) {}
	virtual bool isImpassable() const { return true; }
};

class Ladder : public Surface {
public:
	Ladder(int startX, int startY, StudentWorld* sw)
		: Surface(IID_LADDER, startX, startY, sw) {}
	bool isClimbable() const { return true; }
};

class Bonfire : public Actor {
public:
	Bonfire(int startX, int startY, StudentWorld* sw)
		: Actor(IID_BONFIRE, startX, startY, -1, sw) {}
	virtual void doSomething();
	virtual bool isBarrelBurner() const { return true; }
};

class Burp : public Actor {
public:
	Burp(int startX, int startY, int dir, StudentWorld* sw)
		: Actor(IID_BURP, startX, startY, dir, sw), burp_num(5) {}
	virtual void doSomething();
private:
	int burp_num;
};

class Extra_Life : public Goodie {
public:
	Extra_Life(int startX, int startY, StudentWorld* sw)
		: Goodie(IID_EXTRA_LIFE_GOODIE, startX, startY, 50, sw) {}
};

class Garlic : public Goodie {
public:
	Garlic(int startX, int startY, StudentWorld* sw)
		: Goodie(IID_GARLIC_GOODIE, startX, startY, 25, sw) {}
};

// Students:  Add code to this file, Actor.cpp, StudentWorld.h, and StudentWorld.cpp

#endif // ACTOR_H_
