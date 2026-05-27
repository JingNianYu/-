//饲养员

#pragma once
#include<iostream>
#include "worker.h"
using namespace std;

//老板类
class Feeder :public Worker
{
public:

	Feeder(int id, string n, int d);

	virtual void showInfo();

	virtual string getDeptName();
};
