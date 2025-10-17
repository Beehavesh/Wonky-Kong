#include "Actor.h"
#include "StudentWorld.h"
using namespace std;

int Actor::HorizontalDirection()
{
	int r = randInt(1, 2);
	if (r == 1)
		return right;
	else
		return left;
}

void Actor::reverseHorizontalDirection()
{
	if (getDirection() == right)
		setDirection(left);
	else if (getDirection() == left)
		setDirection(right);
}

void Player::doSomething() {
	int value;
	if (!isAlive())
		return;
	else if (isJumping != 0)
	{
		switch (isJumping)
		{
		case 1:
		case 2:
		case 3:
		{
			if (getDirection() == right && getWorld()->canActorMoveTo(this, getX() + 1, getY()))
			{
				if (!getWorld()->isVerticalMovementEnabledAt(getX(), getY()))
				{
					moveTo(getX() + 1, getY());
					isJumping++;
					return;
				}
				else
				{
					isJumping = 0;
					return;
				}
			}
			else if (getDirection() == left && getWorld()->canActorMoveTo(this, getX() - 1, getY()))
			{
				if (!getWorld()->isVerticalMovementEnabledAt(getX(), getY()))
				{
					moveTo(getX() - 1, getY());
					isJumping++;
					return;
				}
				else
				{
					isJumping = 0;
					return;
				}
			}
			else
			{
				isJumping = 0;
				return;
			}
			break;
		}
		case 4:
		{
			if (!getWorld()->isVerticalMovementEnabledAt(getX(), getY()) && getWorld()->canActorMoveTo(this, getX(), getY() - 1))
				moveTo(getX(), getY() - 1);
			isJumping = 0;
			return;
		}
		}
	}
	else if (!getWorld()->canJumpFrom(getX(), getY() - 1) && !getWorld()->isVerticalMovementEnabledAt(getX(), getY()))
	{
		moveTo(getX(), getY() - 1);
		return;
	}
	else if (isFrozen != 0)
	{
		isFrozen--;
		return;
	}
	else 
	{
		getWorld()->getKey(value);
		switch (value)
		{
		case KEY_PRESS_LEFT:
		{
			if (getDirection() != left)
				setDirection(left);
			else if (getWorld()->canActorMoveTo(this, getX() - 1, getY()))
				moveTo(getX() - 1, getY());
			break;
		}
		case KEY_PRESS_RIGHT:
		{
			if (getDirection() != right)
				setDirection(right);
			else if (getWorld()->canActorMoveTo(this, getX() + 1, getY()))
				moveTo(getX() + 1, getY());
			break;
		}
		case KEY_PRESS_UP:
		{
			if (getWorld()->canActorMoveTo(this, getX(), getY() + 1) && getWorld()->isVerticalMovementEnabledAt(getX(), getY()))
				moveTo(getX(), getY() + 1);
			break;
		}
		case KEY_PRESS_DOWN:
		{
			if (getWorld()->canActorMoveTo(this, getX(), getY() - 1) && getWorld()->isVerticalMovementEnabledAt(getX(), getY()) || getWorld()->isVerticalMovementEnabledAt(getX(), getY() - 1))
				moveTo(getX(), getY() - 1);
			break;
		}
		case KEY_PRESS_TAB:
		{
			if (m_burps > 0)
			{
				m_burps--;
				getWorld()->playSound(SOUND_BURP);
				if (getDirection() == right)
					getWorld()->addActor(new Burp(getX() + 1, getY(), right, getWorld()));
				else if (getDirection() == left)
					getWorld()->addActor(new Burp(getX() - 1, getY(), left, getWorld()));
			}
			break;
		}
		case KEY_PRESS_SPACE:
		{
			getWorld()->playSound(SOUND_JUMP);
			if ((getWorld()->canActorMoveTo(this, getX(), getY() + 1)) && isJumping == 0)
			{
				moveTo(getX(), getY() + 1);
				if (!getWorld()->isVerticalMovementEnabledAt(getX(), getY()))
					isJumping = 1;
			}
			break;
		}
		}
		return;
	}
}

void Player::beAttacked() {
	getWorld()->decLives(); 
	getWorld()->playSound(SOUND_PLAYER_DIE);
	setDead(); 
	return;
}

void Enemy::moveHorizontal() {
	if (getDirection() == right)
		if (getWorld()->canActorMoveTo(this, getX() + 1, getY()) && getWorld()->canJumpFrom(getX() + 1, getY() - 1))
			moveTo(getX() + 1, getY());
		else
			reverseHorizontalDirection();
	else if (getDirection() == left)
		if (getWorld()->canActorMoveTo(this, getX() - 1, getY()) && getWorld()->canJumpFrom(getX() - 1, getY() - 1))
			moveTo(getX() - 1, getY());
		else
			reverseHorizontalDirection();
	reset();
}

void Enemy::beAttacked() {
	setDead();
	getWorld()->playSound(SOUND_ENEMY_DIE);
	getWorld()->increaseScore(100);
}

void Goodie::doSomething() {
	if (!isAlive())
		return;
	if (getWorld()->isPlayerColocatedWith(this))
	{
		getWorld()->increaseScore(score_amount);
		getWorld()->playSound(SOUND_GOT_GOODIE);
		if (score_amount == 25)
			getWorld()->addPlayerBurps();
		else if (score_amount == 50)
			getWorld()->incLives();
		setDead();
	}
}

void Kong::doSomething() {
	if (!isAlive())
		return;
	increaseAnimationNumber();
	if ((sqrt(getWorld()->distanceToPlayerSquared(this)) <= 2) && !fleeing)
	{
		fleeing = true;
		reset();
		return;
	}
	else if (!fleeing && ticker() == max(200 - 50 * getWorld()->getLevel(), 50))
	{
		if (getDirection() == right)
			getWorld()->addActor(new Barrel(getX() + 1, getY(), right, getWorld()));
		else if (getDirection() == left)
			getWorld()->addActor(new Barrel(getX() - 1, getY(), left, getWorld()));
		reset();
		return;
	}
	if (ticker() == 5 && fleeing)
	{
			moveTo(getX(), getY() + 1);
			if (getY() == 20)
			{
				getWorld()->increaseScore(1000);
				getWorld()->playSound(SOUND_FINISHED_LEVEL);
				getWorld()->setLevelFinished();
			}
		reset();
		return;
	}
	tick();
}

void Fireball::doSomething() {
	if (!isAlive())
		return;
	else if (getWorld()->isPlayerColocatedWith(this))
	{
		getWorld()->attackPlayer();
		return;
	}
	else if (ticker() == 10)
	{
		int r = randInt(1, 3);
		if (getWorld()->isVerticalMovementEnabledAt(getX(), getY()) && getWorld()->canActorMoveTo(this, getX(), getY() + 1) && !isClimbingDown)
		{
			if (isClimbingUp || r == 1)
			{
				isClimbingUp = true;
				moveTo(getX(), getY() + 1);
				if (getWorld()->isPlayerColocatedWith(this))
				{
					getWorld()->attackPlayer();
				}
				reset();
				return;
			}
		}
		else if (getWorld()->isVerticalMovementEnabledAt(getX(), getY() - 1) && !isClimbingUp)
		{
			if (isClimbingDown || r == 1)
			{
				isClimbingDown = true;
				moveTo(getX(), getY() - 1);
				if (getWorld()->isPlayerColocatedWith(this))
				{
					getWorld()->attackPlayer();
				}
				reset();
				return;
			}
		}
		if (isClimbingUp && !getWorld()->isVerticalMovementEnabledAt(getX(), getY() + 1))
		{
			isClimbingUp = false;
			return;
		}
		else if (isClimbingDown && !getWorld()->isVerticalMovementEnabledAt(getX(), getY() - 1))
		{
			isClimbingDown = false;
			return;
		}
		moveHorizontal();
		if (getWorld()->isPlayerColocatedWith(this))
		{
			getWorld()->attackPlayer();
			return;
		}
	}
	tick();
}

void Fireball::beAttacked() {
	Enemy::beAttacked();
	int r = randInt(1, 3);
	if (r == 1)
		getWorld()->addActor(new Garlic(getX(), getY(), getWorld()));
}

void Koopa::doSomething() {
	if (!isAlive())
		return;
	else if (getWorld()->isPlayerColocatedWith(this) && cooldown == 0)
	{
		getWorld()->freezePlayer();
		cooldown = 50;
		return;
	}
	else if (cooldown > 0)
	{
		cooldown--;
	}
	if (ticker() == 10)
	{
		moveHorizontal();
		if (getWorld()->isPlayerColocatedWith(this))
		{
			getWorld()->freezePlayer();
			cooldown = 50;
			return;
		}
	}
	tick();
}

void Koopa::beAttacked() {
	Enemy::beAttacked();
	int r = randInt(1, 3);
	if (r == 1)
		getWorld()->addActor(new Extra_Life(getX(), getY(), getWorld()));
}

void Barrel::doSomething() {
	if (!isAlive())
		return;
	else if (getWorld()->isPlayerColocatedWith(this))
	{
		getWorld()->attackPlayer();
		return;
	}
	else if (getWorld()->isBarrelBurnerAt(getX(), getY()))
	{
		setDead();
		return;
	}
	else if (getWorld()->canActorMoveTo(this, getX(), getY() - 1))
	{
		moveTo(getX(), getY() - 1);
		if (!getWorld()->canActorMoveTo(this, getX(), getY() - 1))
			reverseHorizontalDirection();
		return;
	}
	else if (ticker() == 10)
	{
		if (getDirection() == right)
		{
			if (getWorld()->canActorMoveTo(this, getX() + 1, getY()))
				moveTo(getX() + 1, getY());
			else
				reverseHorizontalDirection();
		}
		else if (getDirection() == left)
		{
			if (getWorld()->canActorMoveTo(this, getX() - 1, getY()))
				moveTo(getX() - 1, getY());
			else
				reverseHorizontalDirection();
		}
		if (getWorld()->isPlayerColocatedWith(this))
		{
			getWorld()->attackPlayer();
			return;
		}
		reset();
	}
	tick();
}

void Barrel::beAttacked() {
	Enemy::beAttacked();
}

void Burp::doSomething() {
	if (!isAlive())
		return;
	burp_num--;
	if (burp_num <= 0)
	{
		setDead();
		return;
	}
	getWorld()->attackActorsAt(getX(), getY());
}

void Bonfire::doSomething() {
	increaseAnimationNumber();
	if (getWorld()->isPlayerColocatedWith(this))
		getWorld()->attackPlayer();
}

// Students:  Add code to this file, Actor.h, StudentWorld.h, and StudentWorld.cpp
