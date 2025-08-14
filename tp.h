#ifndef TP_H
#define TP_H

#include "provided.h"
#include <unordered_set>

class TravelPlanner : public TravelPlannerBase
{
public:
	TravelPlanner(const FlightManagerBase& flight_manager, const AirportDB& airport_db);
	virtual void add_preferred_airline(std::string airline);
	virtual bool plan_travel(std::string source_airport, std::string destination_airport,
		int start_time, Itinerary& itinerary) const;
private:
	std::unordered_set<std::string> preferredAirlines_;
};

#endif