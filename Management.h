//管理类
/*
1.与用户交互菜单界面
2.对职工的操作：增、删、改、查
3.文件操作
*/


#pragma once  //防止头文件重复包含
#include<iostream>
#include<vector>
#include<fstream>
#include<algorithm>
#include<string>

#include "worker.h"
#include "Feeder.h"
#include "Vet.h"
#include "Guard.h"

#define FILENAME "职工名单.txt"
using namespace std;


class Management
{
public:

	Management();

	//展示与用户交互菜单
	void Show_Menu();

	//0.退出系统
	void ExitSystem();


	//记录职工人数
	int m_EmpNum;

	//职工容器
	vector<Worker*> m_EmpVector;

	//1.添加职工
	void Add_Emp();

	//保存文件
	void save();

	//判断文件是否为空
	bool m_FileIsEmpty;

	//统计文件中职工人数
	int get_EmpNum();
	
	//初始化职工
	void init_Emp();


	//2.显示职工信息
	void Show_Emp();


	//3.删除对应编号职工
	void Del_Emp();

	//判断职工是否存在，存在返回位置，否则返回-1
	int IsExist(int id);


	//4.修改对应编号的职工
	void Mod_Emp();


	//5.查找职工，可按编号或按姓名
	void Find_Emp();


	//6.排序职工
	void Sort_Emp();


	//7.清空文件
	void Clear_File();

	~Management();

};
