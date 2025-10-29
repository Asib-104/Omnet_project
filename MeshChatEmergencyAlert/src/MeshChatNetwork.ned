package meshchatemergencyalert;

import ned.DelayChannel;

simple EmergencyApp
{
    gates:
        inout port[];
}

network MeshChatNetwork
{
    parameters:
        int numNodes = default(6);
    submodules:
        node[numNodes]: EmergencyApp {
            parameters:
                @display("i=device/laptop");
        }
    connections:
        node[0].port++ <--> Channel <--> node[1].port++;
        node[0].port++ <--> Channel <--> node[2].port++;
        node[0].port++ <--> Channel <--> node[3].port++;
        node[0].port++ <--> Channel <--> node[4].port++;
        node[0].port++ <--> Channel <--> node[5].port++;

        node[1].port++ <--> Channel <--> node[2].port++;
        node[1].port++ <--> Channel <--> node[3].port++;
        node[1].port++ <--> Channel <--> node[4].port++;
        node[1].port++ <--> Channel <--> node[5].port++;

        node[2].port++ <--> Channel <--> node[3].port++;
        node[2].port++ <--> Channel <--> node[4].port++;
        node[2].port++ <--> Channel <--> node[5].port++;

        node[3].port++ <--> Channel <--> node[4].port++;
        node[3].port++ <--> Channel <--> node[5].port++;

        node[4].port++ <--> Channel <--> node[5].port++;
}

channel Channel extends ned.DelayChannel
{
    delay = 10ms;
}
