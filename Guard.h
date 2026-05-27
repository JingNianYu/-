//∞≤±£¿‡

#pragma once
#include<iostream>
#include "worker.h"
using namespace std;


class Guard :public Worker
{
public:

	Guard(int id, string n, int d);

	virtual void showInfo();

	virtual string getDeptName();
};
