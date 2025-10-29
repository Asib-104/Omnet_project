#include "EmergencyApp.h"

Define_Module(EmergencyApp);

void EmergencyApp::initialize()
{
    isAlive = true;
    failProb = 0.10;
    myId = getIndex();
    numNodes = getParentModule()->par("numNodes").intValue();

    if (myId == 0)
        scheduleAt(simTime() + 3.0, new cMessage("EMERGENCY_START"));

    scheduleAt(simTime() + 2.0, new cMessage("FAILURE_CHECK"));
}

void EmergencyApp::broadcastEmergency()
{
    int msgId = intuniform(1000, 9999);
    EmergencyMessage *msg = new EmergencyMessage("alert");
    msg->setOriginator(myId);
    msg->setMessageId(msgId);
    msg->setIsAck(false);
    msg->setHops(0);
    msg->setContent("EMERGENCY: Evacuate now!");

    receivedMessages.insert(msgId);
    ackCount[msgId] = 0;

    broadcastCopy(msg);
    delete msg;
}

void EmergencyApp::broadcastCopy(EmergencyMessage *msg)
{
    for (int i = 0; i < gateSize("port$o"); i++) {
        EmergencyMessage *copy = msg->dup();
        send(copy, "port$o", i);
    }
}

void EmergencyApp::sendAck(int messageId)
{
    EmergencyMessage *ack = new EmergencyMessage("ack");
    ack->setOriginator(myId);
    ack->setMessageId(messageId);
    ack->setIsAck(true);
    ack->setHops(0);
    ack->setContent("ACK");
    for (int i = 0; i < gateSize("port$o"); i++)
        send(ack->dup(), "port$o", i);
    delete ack;
}

void EmergencyApp::handleAck(EmergencyMessage *ackMsg)
{
    ackCount[ackMsg->getMessageId()]++;
    EV << "Node[" << myId << "] received ACK for alert " << ackMsg->getMessageId()
       << " (" << ackCount[ackMsg->getMessageId()] << ")\n";
}

void EmergencyApp::handleMessage(cMessage *msg)
{
    if (!isAlive) { delete msg; return; }

    if (strcmp(msg->getName(), "EMERGENCY_START") == 0) {
        broadcastEmergency();
        delete msg;
        return;
    }
    else if (strcmp(msg->getName(), "FAILURE_CHECK") == 0) {
        // Optional: node failure/recovery logic here
        scheduleAt(simTime() + 2.0, msg);
        return;
    }

    EmergencyMessage *emsg = check_and_cast<EmergencyMessage*>(msg);
    if (emsg->isAck()) {
        handleAck(emsg);
    } else {
        if (receivedMessages.find(emsg->getMessageId()) == receivedMessages.end()) {
            receivedMessages.insert(emsg->getMessageId());
            EV << "Node[" << myId << "] received EMERGENCY " << emsg->getMessageId()
               << " at hop " << emsg->getHops() << "\n";
            emsg->setHops(emsg->getHops() + 1);
            broadcastCopy(emsg);
            sendAck(emsg->getMessageId());
        }
    }
    delete emsg;
}
