// ﬁ“Ω¿‡

#pragma once
#include<iostream>
#include "worker.h"
using namespace std;


class Vet :public Worker
{
public:
	
	Vet(int id, string n, int d);

	virtual void showInfo();

	virtual string getDeptName();
};