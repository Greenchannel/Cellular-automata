/*
总框架:
用户输入projectName作为目录名
存储frame文件 frame_0是演化起始
然后输入要模拟多少frame(数量要校验)
然后按部就班for循环
每计算一frame
就在命令行显示 并且保存输入
草稿区 总结后写readme
先输入项目名字 然后去创建对应目录
*/
#include <iostream>
#include <string>
#include <windows.h>
#include <filesystem>
int main(){
    std::string projectName="";
    std::cout<<"please enter the project name:";
    std::cin>>projectName;
    std::cout<<"\n";
    if (projectName==""){
        std::cout<<"It`s not a legal input\n";
        system("pause");
    }
    std::filesystem::create_directories(projectName);
    int frameNum=0;
    std::cout<<"Please enter the number of frames:";
    std::cin>>frameNum;
    std::cout<<"\n";
    if (frameNum=0){
        std::cout<<"It`s not a legal input\n";
    }
    int max_weight=25;
    int max_height=40;
    
    return 0;
}