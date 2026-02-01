#include <vector>
#include <memory>
#include <iostream>
#include <algorithm>

int robotPerformance[2][4] = {{300, 100, 150, 250}, {0, 100, 200, 300}};

enum RobotType {
	ENGINEER,
	INFANTRY_LEVEL_ONE,
	INFANTRY_LEVEL_TWO,
	INFANTRY_LEVEL_THREE
};

enum PerformanceType {
	HEALTH,
	HEAT
};

enum RobotClass {
	INFANTRY_CLASS,
	ENGINEER_CLASS
};

class Robot { // Robot Base Class
private:
	int _maxHealth;
	int _health;
	int _team;
	int _identifier;
public:
	virtual ~Robot() = default;
	virtual int getHeat() { return 0; }
	virtual void setHeat(int heat) { }
	virtual int getMaxHeat() { return 0; }
	virtual void setMaxHeat(int maxHeat) { }
	virtual int getClass() { return -1; } // -1 means unknown class
	virtual int getLevel() { return 0; }
	virtual void initialize() { }
	virtual void setLevel(int level) { }
	int getHealth() {
		return _health;
	}
	void setHealth(int health) {
		_health = health;
	}
	int getMaxHealth() {
		return _maxHealth;
	}
	void setMaxHealth(int maxHealth) {
		_maxHealth = maxHealth;
	}
	int getTeam() {
		return _team;
	}
	void setTeam(int team) {
		_team = team;
	}
	int getIdentifier() {
		return _identifier;
	}
	void setIdentifier(int id) {
		_identifier = id;
	}
};

class Infantry : public Robot { // Infantry : inheritage from Robot
private:
	int _class; 
	int _maxHeat;
	int _heat;
	int _level;
public:
	int getHeat() override {
		return _heat;
	}
	void setHeat(int heat) override {
		_heat = heat;
	}
	int getMaxHeat() override {
		return _maxHeat;
	}
	void setMaxHeat(int maxHeat) override {
		_maxHeat = maxHeat;
	}
	int getClass() override {
		return _class;
	}
	int getLevel() override {
		return _level;
	}
	void setLevel(int level) {
		RobotType INFANTRY_LEVEL = static_cast<RobotType>(level);
		setMaxHealth(robotPerformance[HEALTH][INFANTRY_LEVEL]);
		setHealth(getMaxHealth());
		setMaxHeat(robotPerformance[HEAT][INFANTRY_LEVEL]);
	}
	Infantry() { _class = INFANTRY_CLASS; }
};

class Engineer : public Robot { // Engineer : inheritage from Robot
private:
	int _class;
public:
	int getClass() override {
		return _class;
	}
	void initialize() override {
		setMaxHealth(robotPerformance[HEALTH][ENGINEER]);
		setHealth(getMaxHealth());
	}
	Engineer() { _class = ENGINEER_CLASS; }
};

class Manager {
private:
	std::vector<std::shared_ptr<Robot>> _robots;
	std::vector<std::shared_ptr<Robot>> _destroyedRobots;
public:
	void check_heat(int timeVariation) {
		for (auto i = _robots.begin(); i != _robots.end(); ) {
			auto& r = *i; 
			if (r->getClass() == INFANTRY_CLASS) { // if it's Infantry, then handle the heat.
				int heat = r->getHeat(), maxHeat = r->getMaxHeat();
				if (heat > maxHeat) { // if heat has already been maxed out and even more, then it'll cause damage.
					int health = r->getHealth(), damage = std::min(heat - maxHeat, timeVariation);
					if (damage >= health)  { // if damage is larger than health, the robot would be destroyed.
    					_destroyedRobots.push_back(r);
    					std::cout << "D " << r->getTeam() << " " << r->getIdentifier() << "\n"; 
    					i = _robots.erase(i);
					} else {
						i ++;
						r->setHeat((heat - timeVariation >= 0 ? heat - timeVariation : 0));
						r->setHealth(r->getHealth() - damage);
					} 
				} else {
					r->setHeat((heat - timeVariation >= 0 ? heat - timeVariation : 0));
					i ++; 
				} 
			} else {
				i ++;
			} 
		}
	}
	void add_robot(int type, int team, int id) {
		for (auto& r : _destroyedRobots) { // First searching in the list of destroyed robots.
			if (r->getTeam() == team && r->getIdentifier() == id && r->getClass() == type) { // If found, doing initialize.
				r->setHealth(r->getMaxHealth());
				if (type == INFANTRY_CLASS) {
					r->setHeat(0);
				}
				_robots.push_back(r);
				auto it = std::find(_destroyedRobots.begin(), _destroyedRobots.end(), r);
				if (it != _destroyedRobots.end()) {
   					_destroyedRobots.erase(it);
				}
				return;
			}
		}
		for (auto& r : _robots) { // Then searching in the list of normal robots.
			if (r->getTeam() == team && r->getIdentifier() == id && r->getClass() == type) { // If found, then return.
				return;
			}
		}
		if (type == INFANTRY_CLASS) {
			auto newRobot = std::make_shared<Infantry>();
			newRobot->setLevel(1);
			newRobot->setHeat(0);
			newRobot->setTeam(team);
			newRobot->setIdentifier(id);
			_robots.push_back(newRobot);
		} else if (type == ENGINEER_CLASS) {
			auto newRobot = std::make_shared<Engineer>();
			newRobot->initialize();
			newRobot->setTeam(team);
			newRobot->setIdentifier(id);
			_robots.push_back(newRobot);
		}
	}
	void find_and_damage_robot(int damage, int team, int id) {
		for (auto& r : _robots) { // Searching in the list of normal robots.
			if (r->getTeam() == team && r->getIdentifier() == id) { // If found.
				if (r->getHealth() <= damage) { // If destroyed...
					_destroyedRobots.push_back(r);
    				std::cout << "D " << r->getTeam() << " " << r->getIdentifier() << "\n"; 
    				auto it = std::find(_robots.begin(), _robots.end(), r);
					if (it != _destroyedRobots.end()) {
   						_robots.erase(it);
					}
				} else { // ...or not.
					r->setHealth(r->getHealth() - damage);
				}
				return;
			}
		}
		 // End if nothing has been found.
	}
	void heat_robot(int heat, int team, int id) {
		for (auto& r : _robots) { // Searching in the list of normal robots.
			if (r->getTeam() == team && r->getIdentifier() == id) { // If found.
				if (r->getClass() == INFANTRY_CLASS) { // If it's infantry.
					r->setHeat(r->getHeat() + heat);
				}
			}
		}
		 // End if nothing has been found.
	}
	void upgrade_robot(int level, int team, int id) {
		for (auto& r : _robots) { // Searching in the list of normal robots.
			if (r->getTeam() == team && r->getIdentifier() == id) { // If found.
				if (r->getClass() == INFANTRY_CLASS && r->getLevel() < level) { // If it's infantry whose level lower than the target level.
					r->setLevel(level);
				}
			}
		}
		 // End if nothing has been found.
	}
} robotsManager;

int main() {
	int n;
	std::cin >> n;
	while (n --) {
		int time, team, id, param;
		char command;
		int lastTime = time;
		std::cin >> time >> command >> team >> id >> param;
		robotsManager.check_heat(time - lastTime);
		if (command == 'A') {
			robotsManager.add_robot(param, team, id);
		} else if (command == 'F') {
			robotsManager.find_and_damage_robot(param, team, id);
		} else if (command == 'H') {
			robotsManager.heat_robot(param, team, id);
		} else if (command == 'U') {
			robotsManager.upgrade_robot(param, team, id);
		}
	}
	return 0;
}
