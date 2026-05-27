#include "Vet.h"

Vet::Vet(int id, string n, int d) :Worker(id, n, d) {}

void Vet::showInfo()
{
	cout << "职工编号：" << m_Id 
	<< "\t职工姓名：" << m_Name 
	<< "\t岗位：" << getDeptName() 
	<<"\t岗位职责：给动物们看病"
	<< endl;
}

string Vet::getDeptName()
{
	return string("兽医");
}

