#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <sstream>
#include <algorithm>
#include "Bin.hpp"
#include "Shipment.hpp"
using namespace std;

class Store {
    public:
        void createBin(string bin_id, double capacity, string bin_type);
        void processQueue();
        void receiveDirect(shared_ptr<Shipment> s, string bin_id);
        shared_ptr<Bin> findBestBin(shared_ptr<Shipment> s);
        void receiveBulk(shared_ptr<Shipment> s);
        void tick(int units);
        bool shipmentExists(string id);
        void checkSpoilage();
        void receive(istringstream& iss);

    private:
        int getNumId(string id);
        vector<shared_ptr<Bin>> bins;
        list<shared_ptr<Shipment>> waiting;
        list<shared_ptr<Shipment>> all_shipments;
};