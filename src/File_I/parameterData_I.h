#pragma once

#include<iostream>

#include<fstream>

class ParameterData {
private:
	int max_steps;
	int speed;
	int battery_per_cost_unit;
	int battery_per_work_step;
	int recharge_per_step;
	int count;
public:
	ParameterData(): count(0), max_steps(0), speed(0), battery_per_cost_unit(0), battery_per_work_step(0), recharge_per_step(0){}

	bool Load(std::string filePath);

	//getters
	int getMaxSteps() const;
	int getSpeed() const;
	int getBatteryPerCostUnit() const;
	int getBatteryPerWorkStep() const;
	int getRechargePerStep() const;

};