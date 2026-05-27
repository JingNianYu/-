//职工类
/*
分类：普通职工、经理、老板
属性：编号、姓名、部门编号
行为：岗位信息描述、获取岗位名称

*/


#pragma once
#include<iostream>
#include<string>
using namespace std;

//职工抽象基类
class Worker
{
public:
	//显示个人信息
	virtual void showInfo() = 0;

	//获取岗位名称
	virtual string getDeptName() = 0;

	//职工编号
	int m_Id;

	//职工姓名
	string m_Name;

	//所在部门名称的编号
	int m_DeptId;

	Worker() {}
	Worker(int id, string n, int d) :m_Id(id), m_Name(n), m_DeptId(d) {}
};