// Freight charges based on the following:
// Base charge is $100 for freight up to 250 Lbs
// Anything above 250 Lbs is $5/lb extra charge
// Anything outside of a shipping radius of 30 miles is $0.50/mile

#include <iostream>
using namespace std;

int main()
{
	float base_weight = 100.00, extra_mile = .50, extra_pound = 5.00, total_shipping,
	total_weight, distance_charge, distance, total_delivery, total_miles, weight_upcharge;


cout << "How far in miles is the delivery destination? " << endl;
cin >> distance;
{

	if (distance < 30)
		cout << "Distance charges are : " << "NO CHARGE! - within 30 mile radius" << endl;
else
	distance_charge = extra_mile * (distance - 30);
	cout << "Total delivery charges are: " << distance_charge << endl;
	}

cout << "What is the total weight of the freight object? " << endl;
cin >> total_weight;
{

	if (total_weight < 250)
		cout << "Total weight charges are : " << base_weight << endl;
	else
		weight_upcharge = extra_pound * (total_weight - 250) + base_weight;
	cout << "Total delivery charges are: " << weight_upcharge << endl;
}


total_shipping = distance_charge + weight_upcharge;	

cout << "Total delivery charges for this shipment (weight & distance) are:  " << total_shipping << endl;


return 0;
}