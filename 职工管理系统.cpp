#include<iostream>

#include "Management.h"
#include "worker.h"
#include "Feeder.h"
#include "Vet.h"
#include "Guard.h"

using namespace std;
int main()
{
	//实例化管理类对象
	Management wm;

	//定义choice记录用户选择的操作
	int choice;
	while (1)
	{
		//调用展示菜单,让用户选择
		wm.Show_Menu();
		cout << "请输入您的选择：";
		cin >> choice;
		cout << endl;

		switch (choice)
		{
		case 0://退出系统
			wm.ExitSystem();
			break;

		case 1://添加职工
			wm.Add_Emp();
			break;

		case 2://显示职工
			wm.Show_Emp();
			break;

		case 3://删除职工
			wm.Del_Emp();
			break;

		case 4://修改职工
			wm.Mod_Emp();
			break;

		case 5://查找职工
			wm.Find_Emp();
			break;

		case 6://排序职工
			wm.Sort_Emp();
			break;

		case 7://清空文件
			wm.Clear_File();
			break;

		default://清空屏幕回到输入
			system("cls");
			break;
		}
	}


	

	
	return 0;
}