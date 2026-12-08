#ifndef ROAD_H
#define ROAD_H
class Road{
    private:
    int destinationID;
    double distance;
    int speedLimit;
    bool isOpen;
    bool isBidirectional;
    public:
    Road*next;
    Road(int DesID , double Distance , int Limit ,bool isBidirection);
    int getDestinsationId();
    bool getbiDirectional();
    void setOpen(bool open);
    void setDistance(double Distance);
    void setLimit(int Limit);
    void setroadStatus(bool isopen);
    bool getroadStatus();
    int getSpeedLimit();
    double getDIstance();
};

#endif