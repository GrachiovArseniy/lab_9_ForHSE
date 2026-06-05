#include <iostream>
#include<vector>
#include<string>
using namespace std;
template <typename keyT,typename ElemT, typename sumT>
struct GroupeInfo
{
	keyT key;
	int count;
	ElemT minElem;
	ElemT maxElem;
	sumT sum;
	double avg;
};

template <typename T, typename KeyFuncT, typename ValueFuncT>
auto groupeStats(T* arr, int n, KeyFuncT keyFunc, ValueFuncT valueFunc)
{
	using KeyT = decltype(keyFunc(arr[0]));
	using ValueT = decltype(valueFunc(arr[0]));

	vector<GroupeInfo<KeyT, T, ValueT>> groups;
	for (int i = 0; i < n; i++)
	{
		KeyT elemKey = keyFunc(arr[i]);
		bool found = false;
		int index = 0;
		for (int j = 0; j < groups.size(); j++)
		{
			if (groups[j].key == elemKey)
			{
				index = j;
				found = true;
				break;
			}
		}
		if (!found)
		{
			GroupeInfo<KeyT, T, ValueT> newGroup;
			newGroup.key = elemKey;
			newGroup.count = 1;
			newGroup.minElem = arr[i];
			newGroup.maxElem = arr[i];
			newGroup.sum = valueFunc(arr[i]);
			newGroup.avg = 0.0;
			groups.push_back(newGroup);
		}
		else
		{
			groups[index].count++;
			if (arr[i] < groups[index].minElem)
			{
				groups[index].minElem = arr[i];
			}
			if (arr[i] > groups[index].maxElem)
			{
				groups[index].maxElem = arr[i];
			}
			groups[index].sum += valueFunc(arr[i]);
		}
	}
	for (int i = 0; i < groups.size(); i++)
	{
		groups[i].avg = groups[i].sum *1.0 / groups[i].count;
	}
	return groups;
}
int main()
{
	cout << "size";
	int size;
	cin >> size;
	int choice;
	cout << "1-int 2-double 3-string";
	cin >> choice;
	switch (choice)
	{
		case 1:
		{
			int* arr = new int[size];
			for (int i = 0; i < size; i++)
			{
				cin >> arr[i];
			}
			auto res = groupeStats(arr, size, [](int x) {return x % 10; }, [](int x) {return x; });
			cout << "key, count, min, max, sum, avg" << endl;
			for (int i = 0; i < res.size(); i++)
			{
				cout << res[i].key << "," << res[i].count << "," << res[i].minElem << "," << res[i].maxElem << "," << res[i].sum << "," << res[i].avg << endl;
			}
			delete[] arr;
			break;
		}
		case 2:
		{
			double* arr = new double[size];
			for (int i = 0; i < size; i++)
			{
				cin >> arr[i];
			}
			auto res = groupeStats(arr, size, [](double x) {if (x < 0) return 0; else if (x <= 10 && x >= 0) return 1; else return 2; }, [](double x) {return x; });
			cout << "key, count, min, max, sum, avg" << endl;
			for (int i = 0; i < res.size(); i++)
			{
				cout << res[i].key << "," << res[i].count << "," << res[i].minElem << "," << res[i].maxElem << "," << res[i].sum << "," << res[i].avg << endl;
			}
			delete[] arr;
			break;
		}
		case 3:
		{
			string* arr = new string[size];
			for (int i = 0; i < size; i++)
			{
				cin >> arr[i];
			}
			auto res = groupeStats(arr, size, [](string x) {return x[0]; }, [](string x) {return x.length(); });
			cout << "key, count, min, max, sum, avg" << endl;
			for (int i = 0; i < res.size(); i++)
			{
				cout << res[i].key << "," << res[i].count << "," << res[i].minElem << "," << res[i].maxElem << "," << res[i].sum << "," << res[i].avg << endl;
			}
			delete[] arr;
			break;
		}
		default:
		{
			cout << "error";
			break;
		}
	}


	
return 0;
}