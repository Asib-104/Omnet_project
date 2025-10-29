#ifndef __MESHCHATEMERGENCYALERT_EMERGENCYAPP_H_
#define __MESHCHATEMERGENCYALERT_EMERGENCYAPP_H_

#include <omnetpp.h>
#include "EmergencyMessage_m.h"
#include <set>
#include <map>

using namespace omnetpp;

class EmergencyApp : public cSimpleModule
{
  private:
    std::set<int> receivedMessages;
    std::map<int, int> ackCount;
    bool isAlive;
    double failProb;
    int myId;
    int numNodes;

    void broadcastEmergency();
    void broadcastCopy(EmergencyMessage *msg);
    void sendAck(int messageId);
    void handleAck(EmergencyMessage *ackMsg);

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
};

#endif
