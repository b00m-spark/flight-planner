#include <iostream>
#include <queue>
#include "tp.h"
#include "provided.h"
using namespace std;

TravelPlanner::TravelPlanner(const FlightManagerBase& flight_manager, const AirportDB& airport_db)
	:TravelPlannerBase(flight_manager, airport_db)
{
}

void TravelPlanner::add_preferred_airline(std::string airline)
{
	preferredAirlines_.insert(airline);
}
struct FlightCompare
{
	bool operator()(const std::pair<int, std::string>& a, const std::pair<int, std::string>& b) {
		return a.first > b.first;
	}
};
bool TravelPlanner::plan_travel(std::string source_airport, std::string destination_airport,
	int start_time, Itinerary& itinerary) const
{
	itinerary.source_airport = source_airport;
	itinerary.destination_airport = destination_airport;
	itinerary.total_duration = 0;

	std::priority_queue<std::pair<int, std::string>, std::vector<std::pair<int, std::string>>, FlightCompare> q;
	q.push({ start_time, source_airport });
	std::unordered_map<string, FlightSegment> map;

	int startTime = start_time;
	int endTime = start_time + get_max_layover();
	int latestArrivalTime = start_time + get_max_duration();
	bool firstFlight = true;
	string sourceAirport;

	while (!q.empty())
	{
		sourceAirport = q.top().second; //explore the first airport in the queue
		q.pop();

		//find out the appropriate start and end time
		auto it = map.find(sourceAirport);
		if (!firstFlight && it != map.end()) {
			int arrivalTime = it->second.departure_time + it->second.duration_sec;
			startTime = arrivalTime + get_min_connection_time();
			endTime = arrivalTime + get_max_layover();
		}

		vector<FlightSegment> flightList = get_flight_manager().find_flights(sourceAirport, startTime, endTime);

		for (std::size_t i = 0; i < flightList.size(); ++i) //trace over flightList
		{
			//if we have preferred airlines and this current airline is not among them, skip this flight
			if (!preferredAirlines_.empty() && preferredAirlines_.find(flightList[i].airline) == preferredAirlines_.end())
				continue;

			string destination = flightList[i].destination_airport;
			int arrivalTime = flightList[i].departure_time + flightList[i].duration_sec;

			//if this flight take us to the destination
			if (destination == destination_airport && arrivalTime <= latestArrivalTime)
			{
				itinerary.total_duration = arrivalTime - start_time;
				itinerary.flights.push_back(flightList[i]);
				string departAirport = flightList[i].source_airport;

				while (departAirport != source_airport)
				{
					//find in map which flight brought us to departAirport
					it = map.find(departAirport);
					if (it != map.end()) {
						itinerary.flights.insert(itinerary.flights.begin(), it->second);
						departAirport = it->second.source_airport;
					}
					else//??
						break;
				}
				return true;
			}
			if (arrivalTime > latestArrivalTime)
				continue;

			it = map.find(destination);
			if (it != map.end()) //if we already have this airport visited
			{
				if (it->second.departure_time + it->second.duration_sec > arrivalTime) //if our current flight can get to that airport earlier, update
					it->second = flightList[i];
			}
			//if we haven't explored this dest airport before
			else if (destination != source_airport)
			{
				q.push({ arrivalTime, destination });
				//map[destination] = flightList[i]; // won't work :(
				map.emplace(destination, flightList[i]);
				//std::cerr << "insert airport " << destination << '\n';
			}
		}
		firstFlight = false;
	}
	return false;
}