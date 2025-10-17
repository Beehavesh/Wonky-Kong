#ifndef STUDENTWORLD_H_
#define STUDENTWORLD_H_

#include "GameWorld.h"
#include <string>
#include <list>
#include "Actor.h"
#include <sstream>
#include <iomanip>
using namespace std;

class Player;
// Students:  Add code to this file, StudentWorld.cpp, Actor.h, and Actor.cpp

class StudentWorld : public GameWorld
{
public:
  StudentWorld(std::string assetPath);
  virtual ~StudentWorld();

  virtual int init();
  virtual int move();
  virtual void cleanUp();

  // Indicate that the player has finished the level.
  void setLevelFinished() { level_finished = true; }

  // Add an actor to the world
  void addActor(Actor* a) { actors.push_back(a); }

  // Can actor move to x,y?
  bool canActorMoveTo(Actor* actor, int x, int y) const;

  // Is the player in the same lacation as an actor?
  bool isPlayerColocatedWith(Actor* actor) const;

  // Is there something here that enables moving up and down?
  bool isVerticalMovementEnabledAt(int x, int y) const;

  // Can the player jump from this square?
  bool canJumpFrom(int X, int Y) const;

  // Is there something here that burns barrels?
  bool isBarrelBurnerAt(int X, int Y) const;

  // What's the square of the distance between the actor and the player?
  // (For a grid with integer coordinates, using square gives exact answer.)
  int distanceToPlayerSquared(Actor* actor) const;

  // Attack the player
  void attackPlayer() { p->beAttacked(); }

  // Freeze the player
  void freezePlayer() { p->beFrozen(); }

  // Attack all actors here
  void attackActorsAt(int X, int Y);

  // Increase the players number of burps
  void addPlayerBurps() { p->addBurps(); }

  void setDisplayText();

  string generate_stats(int s, int l, int ll, int b);

private:
	list <Actor*> actors;
	Player* p;
	int level;
	bool level_finished;
};

#endif // STUDENTWORLD_H_