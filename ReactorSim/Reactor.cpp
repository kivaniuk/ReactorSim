#include "Reactor.h"
#include <algorithm>

void Reactor::setRods(double percent) {
	if (state_ == ReactorState::Scrammed) return;
	rods_ = std::clamp(percent, 0.0, 100.0);
}

void Reactor::update(double dt) {
	double target = 100 - rods_;
	power_ += (target - power_) * 0.1 * dt;
	double cooling = pumpOn_ ? 0.15 : 0.01;
	temp_ += ((power_ * 0.05) - ((temp_ - 290) * cooling)) * dt;
	checkSafety();
}

double Reactor::rods() const {
	return rods_;
}

double Reactor::power() const {
	return power_;
}

double Reactor::temp() const {
	return temp_;
}

double Reactor::thermalMW() const {
	return power_ / 100.0 * ratedThermalMW_;
}

double Reactor::electricMW() const {
	return thermalMW() * efficiency_;
}

void Reactor::scram() {
	rods_ = 100.0;
	if (state_ != ReactorState::CoreDamage)
	{
		state_ = ReactorState::Scrammed;
	}
	else
	{
		return;
	}
	
}
void Reactor::setPump(bool on) {
	pumpOn_ = on;
}

bool Reactor::pumpOn() const {
	return pumpOn_;
}

ReactorState Reactor::state() const {
	return state_;
}

void Reactor::checkSafety() {
	if (state_ == ReactorState::CoreDamage) return;
	if (temp_ >= damageTemp_)
	{
		state_ = ReactorState::CoreDamage;
		return;
	}
	if (state_ != ReactorState::Scrammed) 
	{
		if (temp_ >= scramTemp_ && safetyOn() == true)
		{
			scram();
		}
		else if (temp_ >= warningTemp_)
		{
			state_ = ReactorState::Warning;
		}
		else
		{
			state_ = ReactorState::Normal;
		}
	}
	
}

void Reactor::reset() {
	*this = Reactor();
}

void Reactor::setSafety(bool on) {
	safetyOn_ = on;
}

bool Reactor::safetyOn() const {
	return safetyOn_;
}

