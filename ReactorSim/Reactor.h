#pragma once

enum class ReactorState { Normal, Warning, Scrammed, CoreDamage };

class Reactor {
public:
	void setRods(double percent);
	void update(double dt);
	void setPump(bool on);
	void scram();
	void reset();
	void setSafety(bool on);
	bool pumpOn() const;
	bool safetyOn() const;
	ReactorState state() const;
	double thermalMW() const;
	double electricMW() const;

	double rods() const;
	double power() const;
	double temp() const;

private:
	double rods_ = 40.0;
	double power_ = 60.0;
	double temp_ = 310.0;
	static constexpr double ratedThermalMW_ = 3000.0;
	static constexpr double efficiency_ = 0.33;
	bool pumpOn_ = true;
	bool safetyOn_ = true;
	ReactorState state_ = ReactorState::Normal;
	static constexpr double warningTemp_ = 325.0;
	static constexpr double scramTemp_ = 340.0;
	static constexpr double damageTemp_ = 500.0;
	void checkSafety();
};