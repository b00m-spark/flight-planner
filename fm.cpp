#include <iostream>
#include <fstream>
#include <sstream>
#include <queue>
#include <unordered_map>
#include "fm.h"
#include "bstset.h"
using namespace std;
//fixed
bool operator<(const FlightSegment& a, const FlightSegment& b)
{
	if (a.departure_time != b.departure_time)
		return a.departure_time < b.departure_time;
	return a.duration_sec < b.duration_sec;
}

bool FlightManager::load_flight_data(string filename)
{
	std::ifstream file(filename);
	if (!file) {
		std::cerr << "Error: Unable to open file: " << filename << std::endl;
		return false;
	}

	string line;
	while (getline(file, line))
	{
		std::istringstream ss(line);
		string airline, source, destination;
		string numberS, departTimeS, durationS;
		string arrivalTime;

		if (!getline(ss, airline, ',') || !getline(ss, numberS, ',') ||
			!getline(ss, source, ',') || !getline(ss, destination, ',') ||
			!getline(ss, departTimeS, ',') || !getline(ss, arrivalTime, ',') ||
			!getline(ss, durationS, ','))
			continue;

		int number = std::stoi(numberS);
		int departTime = std::stoi(departTimeS);
		int duration = std::stoi(durationS);

		FlightSegment flight(airline, number, source, destination, departTime, duration);

		auto it = flights_.find(source);
		if (it != flights_.end()) //if flights_ already contain this source airport as key
		{
			it->second.insert(flight);
			//std::cerr << "inserts new flight " << flight.flight_no << '\n';
		}
		else {
			//flights_[source] = BSTSet<FlightSegment>();
			flights_[source].insert(flight);
			//std::cerr << "inserts flight " << flight.flight_no << '\n';
		}
	}

	return true;
}

vector<FlightSegment> FlightManager::find_flights(string source_airport, int start_time, int end_time) const
{
	vector<FlightSegment> result{};

	auto it = flights_.find(source_airport);
	if (it == flights_.end()){
		//std::cerr << "There were no flights from " << source_airport << '\n';
		return result;
	}

	FlightSegment comp("", 0, "", "", start_time, 0);
	BSTSet<FlightSegment>::SetIterator setIt = it->second.find_first_not_smaller(comp);//O(logF)

	//setIt now points to the first flight which has departure time >= start_time
	//or nullptr if there are no such flights
	const FlightSegment* p = setIt.get_and_advance();//O(logF)
	while (p != nullptr) //O(FlogF)
	{
		if (p->departure_time >= end_time)
			return result;

		result.push_back(*p);
		//std::cerr << "\nairline no." << p->flight_no << " depart time: " << p->departure_time << " fits the criteria\n";
		p = setIt.get_and_advance();
	}

	return result;
}
