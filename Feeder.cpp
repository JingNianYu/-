#include "Feeder.h"

Feeder::Feeder(int id, string n, int d) :Worker(id, n, d) {}

void Feeder::showInfo()
{
	cout << "职工编号：" << m_Id
		<< "\t职工姓名：" << m_Name
		<< "\t岗位：" << getDeptName()
		<< "\t岗位职责：照顾动物"
		<< endl;
}

string Feeder::getDeptName()
{
	return string("饲养员");
}
