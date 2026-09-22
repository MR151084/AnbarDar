#include "Store.hpp"
using namespace std;

int Store::getNumId(string id){
    try {
        return stoi(id.substr(1));
    }
    catch (...) {
        return 0;
    }
}

bool Store::shipmentExists(string id){
    return find_if(all_shipments.begin(), all_shipments.end(),
        [&id](shared_ptr<Shipment>& s){return s->getId() == id;}) != all_shipments.end();
}

shared_ptr<Bin> Store::findBestBin(shared_ptr<Shipment> s){

    shared_ptr<Bin> best = nullptr;
    for (auto& b : bins){
        if (! b->canReceive(s))
            continue;
        
        if (best == nullptr)
            best = b;

        else {
            
            if (b->getType() == BIN_TYPE::dedicated && best->getType() != BIN_TYPE::dedicated)
                best = b;
            else if (getNumId(best->getId()) > getNumId(b->getId()))
                best = b;
        }
    }
    return best;
}

void Store::createBin(string bin_id, double capacity, string bin_type){
    if (find_if(bins.begin(), bins.end(), [&bin_id](auto& b){return b->getId() == bin_id;}) != bins.end()){
        cout << "Error: A bin with this ID already exists\n";
        return;
    }
    if (bin_type != BIN_TYPE::standard && bin_type != BIN_TYPE::dedicated && bin_type != BIN_TYPE::cold_storage){
        cout << "Error: Invalid bin type\n";
        return;
    }
    if (capacity <= 0){
        cout << "Error: Invalid capacity\n";
        return;
    }
    bins.push_back(make_shared<Bin>(bin_id, capacity, bin_type));
    cout << "Success: Storage bin " << bin_id << " created successfully\n";
    return;
}

void Store::processQueue(){
    auto wit = waiting.begin();
    while (wit != waiting.end()){
        auto s = *wit;
        auto best = findBestBin(s);
        if (best != nullptr) {
            best->addShipment(s);
            wit = waiting.erase(wit);
        }
        else
            wit++;
    }
}