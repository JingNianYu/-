#include "Guard.h"

Guard::Guard(int id, string n, int d) :Worker(id, n, d) {}

void Guard::showInfo()
{
	cout << "职工编号：" << m_Id
		<< "\t职工姓名：" << m_Name
		<< "\t岗位：" << getDeptName()
		<< "\t岗位职责：保障园区安全"
		<< endl;
}

string Guard::getDeptName()
{
	return string("安保");
}
