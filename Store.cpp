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