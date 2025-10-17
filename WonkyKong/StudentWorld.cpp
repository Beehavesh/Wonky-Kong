#include "StudentWorld.h"
#include "GameConstants.h"
#include <string>
#include "Level.h" // you must include this file to use our Level class
using namespace std;

GameWorld* createStudentWorld(string assetPath)
{
    return new StudentWorld(assetPath);
}

// Students:  Add code to this file, StudentWorld.h, Actor.h, and Actor.cpp

StudentWorld::StudentWorld(string assetPath)
: GameWorld(assetPath), level(0), level_finished(false)
{
}

int StudentWorld::init()
{
    ostringstream oss;
    oss.fill('0');
    oss << setw(2) << level;
    string s = oss.str();
    level_finished = false;
    Level lev(assetPath());
    Level::LoadResult result = lev.loadLevel("Level" + s + ".txt");
    if (result == Level::load_fail_file_not_found || level == 100)
        return GWSTATUS_PLAYER_WON;
    else if (result == Level::load_fail_bad_format)
        return GWSTATUS_LEVEL_ERROR;
    else if (result == Level::load_success)
    {
        for (int y = 0; y < 20; y++)
        {
            for (int x = 0; x < 20; x++)
            {
                Level::MazeEntry me = lev.getContentsOf(x, y); // x=5, y=10
                switch (me)
                {
                case Level::floor:
                    actors.push_back(new Floor(x, y, this));
                    break;
                case Level::ladder:
                    actors.push_back(new Ladder(x, y, this));
                    break;
                case Level::left_kong:
                    actors.push_back(new Kong(x, y, 180, this));
                    break;
                case Level::right_kong:
                    actors.push_back(new Kong(x, y, 0, this));
                    break;
                case Level::fireball:
                    actors.push_back(new Fireball(x, y, this));
                    break;
                case Level::koopa:
                    actors.push_back(new Koopa(x, y, this));
                    break;
                case Level::bonfire:
                    actors.push_back(new Bonfire(x, y, this));
                    break;
                case Level::extra_life:
                    actors.push_back(new Extra_Life(x, y, this));
                    break;
                case Level::garlic:
                    actors.push_back(new Garlic(x, y, this));
                    break;
                case Level::player:
                    p = new Player(x, y, this);
                    break;
                case Level::empty:
                    break;
                }
            }
        }
    }
    return GWSTATUS_CONTINUE_GAME;
}

int StudentWorld::move()
{
    setDisplayText();

    if(p->isAlive())
        p->doSomething();
    else 
        return GWSTATUS_PLAYER_DIED;

    for (list<Actor*>::iterator it = actors.begin(); it != actors.end(); it++)
    {
        if ((*it)->isAlive())
        {
            (*it)->doSomething();
        }
        else
        {
            delete* it;
            it = actors.erase(it);
            if (it == actors.end())
                break;
        }
    }

    if (level_finished)
    {
        level++;
        return GWSTATUS_FINISHED_LEVEL;
    }

    return GWSTATUS_CONTINUE_GAME;
}

void StudentWorld::cleanUp()
{
    if (p != nullptr)
    {
        delete p;
        p = nullptr;
    }
    if (!actors.empty())
    {
        for (list<Actor*>::iterator it = actors.begin(); it != actors.end();)
        {
            delete* it;
            it = actors.erase(it);
        }
    }
}

bool StudentWorld::canActorMoveTo(Actor* actor, int X, int Y) const{
    for (list<Actor*>::const_iterator it = actors.cbegin(); it != actors.cend(); it++)
    {
        if ((*it)->getX() == X && (*it)->getY() == Y && (*it)->isImpassable())
            return false;
    }
    return true;
}

bool StudentWorld::isPlayerColocatedWith(Actor* a) const {
    if (p->getX() == a->getX() && p->getY() == a->getY())
        return true;
    return false;
}

bool StudentWorld::isVerticalMovementEnabledAt(int X, int Y) const {
    for (list<Actor*>::const_iterator it = actors.cbegin(); it != actors.cend(); it++)
    {
        if ((*it)->getX() == X && (*it)->getY() == Y && (*it)->isClimbable())
            return true;
    }
    return false;
}

bool StudentWorld::canJumpFrom(int X, int Y) const{
    for (list<Actor*>::const_iterator it = actors.begin(); it != actors.end(); it++)
    {
        if ((*it)->getX() == X && (*it)->getY() == Y && (*it)->isSurface())
            return true;
    }
    return false;
}

bool StudentWorld::isBarrelBurnerAt(int X, int Y) const {
    for (list<Actor*>::const_iterator it = actors.begin(); it != actors.end(); it++)
    {
        if ((*it)->getX() == X && (*it)->getY() == Y && (*it)->isBarrelBurner())
            return true;
    }
    return false;
}

int StudentWorld::distanceToPlayerSquared(Actor* actor) const {
    return ((actor->getX() - p->getX()) * (actor->getX() - p->getX()) 
        + (actor->getY() - p->getY()) * (actor->getY() - p->getY()));
}

void StudentWorld::attackActorsAt(int X, int Y) {
    for (list<Actor*>::const_iterator it = actors.begin(); it != actors.end(); it++)
    {
        if ((*it)->getX() == X && (*it)->getY() == Y)
            (*it)->beAttacked();
    }
}

void StudentWorld::setDisplayText()
{
    int score = getScore();
    int livesLeft = getLives();
    unsigned int burps = p->numBurps();
    // Next, create a string from your statistics, of the form:
    // Score: 0000100 Level: 03 Lives: 03 Burps: 08
    string s = generate_stats(score, level, livesLeft, burps);
    // Finally, update the display text at the top of the screen with your
    // newly created stats
    setGameStatText(s); // calls our provided GameWorld::setGameStatText
}

string StudentWorld::generate_stats(int s, int l, int ll, int b)
{
    ostringstream oss;
    oss.fill('0');
    oss << "Score: " << setw(7) << s << "  Level: " << setw(2) << l << "  Lives: " << setw(2) << ll << "  Burps: " << setw(2) << b;
    return oss.str();
}

StudentWorld::~StudentWorld() {
    if (!actors.empty())
    {
        cleanUp();
    }
}