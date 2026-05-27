#include "Management.h"


//构造函数
Management::Management()
{
	//读文件
	ifstream ifs;
	ifs.open(FILENAME, ios::in);

	//情况1：文件不存在
	if (!ifs.is_open())
	{
		cout << "注意：文件不存在！" <<endl<<endl;
		//初始化属性
		m_EmpNum = 0;
		m_FileIsEmpty = true;
		ifs.close();
		return;
	}

	//情况2：文件存在，但是数据为空
	char ch;
	ifs >> ch;
	if (ifs.eof())
	{
		cout << "提示：文件为空！" <<endl<<endl;
		//初始化属性
		m_EmpNum = 0;
		m_FileIsEmpty = true;
		return;
	}
	
	//情况3：文件存在，则读取数据
	int num = get_EmpNum();
	m_EmpNum = num;
	//将文件中的数据存入容器
	this->init_Emp();
}


//展示与用户交互菜单(实现)
void Management::Show_Menu()
{
	cout << "**************************" << endl;
	cout << "* 欢迎使用职工管理系统！ *" << endl;
	cout << "*   0.退出管理系统       *" << endl;
	cout << "*   1.增加职工信息       *" << endl;
	cout << "*   2.显示职工信息       *" << endl;
	cout << "*   3.删除离职职工       *" << endl;
	cout << "*   4.修改职工信息       *" << endl;
	cout << "*   5.查找职工信息       *" << endl;
	cout << "*   6.按照编号排序       *" << endl;
	cout << "*   7.清空所有文档       *" << endl;
	cout << "**************************" << endl;
	cout << endl;
}


//0.退出系统
void Management::ExitSystem()
{
	cout << "欢迎下次使用！" << endl;
	cout << endl;
	system("pause");
	exit(0);
}


//1.添加职工
void Management::Add_Emp()
{
	cout << "请输入添加职工数量：";
	int addNum = 0;
	cin >> addNum;
	cout << endl;

	if (addNum <= 0)
	{
		cout << "输入数据有误！" << endl;
	}

	else
	{
		this->m_EmpNum += addNum;

		//添加新数据
		for (int i = 1; i <= addNum; i++)
		{
			int id;
			string name;
			int dSelect;

			cout << "请输入第" << i << "个新职工编号：";
			cin >> id;
			cout << endl;

			cout << "请输入第" << i << "个新职工姓名：";
			cin >> name;
			cout << endl;

			cout << "1.饲养员" << endl << "2.兽医" << endl << "3.安保" << endl;
			cout << endl << "请选择该职工岗位:";
			cin >> dSelect;
			cout << endl;

			Worker* worker = NULL;
			switch (dSelect)
			{
			case 1:
				worker = new Feeder(id,name,1);
				break;
			case 2:
				worker = new Vet(id, name, 2);
				break;
			case 3:
				worker = new Guard(id, name, 3);
				break;
			default:
				break;
			}

			m_EmpVector.push_back(worker);
			
		}

		//职工名单存入文件
		this->save();

		//文件不为空
		m_FileIsEmpty = false;

		cout << "成功添加" << addNum << "名新职工" << endl;
	}

	cout << endl;
	//按任意键后清屏
	system("pause");
	system("cls");
}

//保存文件
void Management::save()
{
	ofstream ofs;

	//写文件
	ofs.open(FILENAME, ios::out);

	for (int i = 0; i < m_EmpNum; i++)
	{
		ofs << m_EmpVector[i]->m_Id << " "
			<< m_EmpVector[i]->m_Name << " "
			<< m_EmpVector[i]->m_DeptId << " " << endl;
	}

	//关闭文件
	ofs.close();
}

//统计文件中职工人数
int Management::get_EmpNum()
{
	ifstream ifs;
	ifs.open(FILENAME, ios::in);

	int id;
	string name;
	int dId;

	int num = 0;

	while (ifs >> id && ifs >> name && ifs >> dId)
	{
		num++;
	}

	return num;
}

//将文件中的数据存入容器
void Management::init_Emp()
{
	ifstream ifs;
	ifs.open(FILENAME, ios::in);

	int id;
	string name;
	int dId;

	while (ifs >> id && ifs >> name && ifs >> dId)
	{
		Worker* worker = NULL;

		switch (dId)
		{
		case 1:
			worker = new Feeder(id, name, dId);
			break;
		case 2:
			worker = new Vet(id, name, dId);
			break;
		case 3:
			worker = new Guard(id, name, dId);
			break;
		default:
			break;
		}

		m_EmpVector.push_back(worker);
	}
	
}


//2.显示职工
void Management::Show_Emp()
{
	//文件判空
	if (m_FileIsEmpty)
	{
		cout <<  "文件不存在或记录为空！" << endl;
	}

	else
	{
		for (int i = 0; i < m_EmpVector.size(); i++)
		{
			m_EmpVector[i]->showInfo();
		}
	}

	
	cout << endl;
	//按任意键后清屏
	system("pause");
	system("cls");
}


//判断职工是否存在，存在返回位置，否则返回-1
int Management::IsExist(int id)
{
	int index = -1;

	for (int i = 0; i < m_EmpVector.size(); i++)
	{
		if (m_EmpVector[i]->m_Id == id)
		{
			index = i;
			break;
		}
	}

	return index;
}

//3.删除职工
void Management::Del_Emp()
{
	//首先判断文件
	if (m_FileIsEmpty)
	{
		cout << "文件不存在或记录为空！" << endl;
	}

	else
	{
		//按照职工编号删除
		cout << "请输入要删除的职工的编号：";
		int id = 0;
		cin >> id;
		cout << endl;

		int index = IsExist(id);

		if (index != -1)
		{
			m_EmpVector.erase(m_EmpVector.begin() + index);
			m_EmpNum--;

			//修改同步到文件
			this->save();

			cout << "删除成功！" << endl;
		}

		else
		{
			cout << "未找到该职工！" << endl;
		}
	}

	cout << endl;
	//按任意键后清屏
	system("pause");
	system("cls");
}


//4.修改职工
void Management::Mod_Emp()
{
	//首先判断文件
	if (m_FileIsEmpty)
	{
		cout << "文件不存在或记录为空！" << endl;
	}

	else
	{
		cout << "请输入要修改的职工的编号：";
		int id;
		cin >> id;
		cout << endl;

		if (IsExist(id) != -1)
		{
			int new_Id = 0;
			string new_Name;
			int new_dSelect = 0;

			cout << "已查到" << id << "号职工" << endl;

			cout << "请输入新的职工编号：";
			cin >> new_Id;
			cout << endl;

			cout << "请输入新的职工姓名：";
			cin >> new_Name;
			cout << endl;

			cout << "1.饲养员" << endl << "2.兽医" << endl << "3.安保" << endl;
			cout << endl << "请输入新的职工岗位：";
			cin >> new_dSelect;
			cout << endl;

			m_EmpVector[IsExist(id)]->m_Id = new_Id;
			m_EmpVector[IsExist(id)]->m_Name = new_Name;
			m_EmpVector[IsExist(id)]->m_DeptId = new_dSelect;

			cout << "修改成功！修改后该职工信息如下：" << endl;
			m_EmpVector[IsExist(id)]->showInfo();
		}

		else
		{
			cout << "未找到该职工！" << endl;
		}
	}

	cout << endl;
	//按任意键后清屏
	system("pause");
	system("cls");
}


//5.查找职工，可按编号或按姓名
void Management::Find_Emp()
{
	//首先判断文件
	if (m_FileIsEmpty)
	{
		cout << "文件不存在或记录为空！" << endl;
	}

	else
	{
		cout << "1.按职工编号" << endl << "2.按职工姓名" << endl;
		cout << endl << "请选择查找方式：";

		int select = 0;
		cin >> select;
		cout << endl;

		switch (select)
		{
		case 1:
		{
			cout << "请输入要查找的职工的编号：";
			int id;
			cin >> id;
			cout << endl;

			if (IsExist(id))
			{
				cout << "查找成功！该职工信息如下：" << endl;
				m_EmpVector[IsExist(id)]->showInfo();
			}
			else
			{
				cout << "查无此人！" << endl;
			}
			break;
		}
		case 2:
		{
			cout << "请输入要查找的职工的姓名：";
			string name;
			cin >> name;
			cout << endl;

			bool flag = 0;
			for (int i = 0; i < m_EmpVector.size(); i++)
			{
				if (m_EmpVector[i]->m_Name == name)
				{
					cout << "查找成功！该职工信息如下：" << endl;
					m_EmpVector[i]->showInfo();

					flag = 1;
					break;
				}
			}

			if (!flag)
			{
				cout << "查无此人！" << endl;
			}

			break;
		}
		default:
		{
			cout << "输入有误！" << endl;
			break;
		}
		}
	}

	cout << endl;
	//按任意键后清屏
	system("pause");
	system("cls");
}


//比较器，编号升序
bool cmp_up(Worker* w1, Worker* w2)
{
	return w1->m_Id < w2->m_Id;
}

//比较器，编号降序
bool cmp_down(Worker* w1, Worker* w2)
{
	return w1->m_Id > w2->m_Id;
}

//6.排序职工
void Management::Sort_Emp()
{
	//首先判断文件
	if (m_FileIsEmpty)
	{
		cout << "文件不存在或记录为空！" << endl;
	}

	else
	{
		cout << "1.按职工编号升序" << endl << "2.按职工编号降序" << endl ;
		cout << endl << "请选择排序方式：";
		int select = 0;
		cin >> select;
		cout << endl;

		switch (select)
		{
		case 1:
			sort(m_EmpVector.begin(), m_EmpVector.end(), cmp_up);
			cout << "排序成功，按职工编号升序如下：" << endl << endl;
			this->Show_Emp();
			break;

		case 2:
			sort(m_EmpVector.begin(), m_EmpVector.end(), cmp_down);
			cout << "排序成功，按职工编号降序如下：" << endl << endl;
			this->Show_Emp();
			break;

		default:
			cout << "输入有误！" << endl;

			cout << endl;
			//按任意键后清屏
			system("pause");
			system("cls");
			break;
		}
	}

}


//7.清空文件
void Management::Clear_File()
{
	cout << "1.确认" << endl << "2.取消"<<endl;
	cout << "请问是否确认清空文件：";

	int select = 0;
	cin >> select;
	cout << endl;

	if (select == 1)
	{
		//若存在，删除文件，并重新创建
		ofstream ofs(FILENAME, ios::trunc);
		ofs.close();

		for (int i = 0; i < m_EmpVector.size(); i++)
		{
			delete m_EmpVector[i];
			m_EmpVector[i] = NULL;
		}
		m_EmpVector.clear();
		m_FileIsEmpty = true;

		cout << "已成功清空！" << endl;
	}

	cout << endl;
	//按任意键后清屏
	system("pause");
	system("cls");
}


//析构函数
Management::~Management()
{
	for (int i = 0; i < m_EmpVector.size(); i++)
	{
		delete m_EmpVector[i];
		m_EmpVector[i] = NULL;
	}
	m_EmpVector.clear();

}

