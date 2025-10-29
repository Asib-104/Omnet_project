message EmergencyMessage
{
    int originator;
    int messageId;
    bool isAck;
    int hops;
    string content;
}
