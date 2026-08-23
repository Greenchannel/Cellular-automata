#include <iostream>
#include <string>
#include <filesystem>
#include <windows.h>
#include <fstream>
#include <vector>
#include <cctype>
#include <sstream>
namespace fs=std::filesystem;
//代码复用(源代码来自website_manager/webm.cpp)
bool checkFile(const std::string& fileName){//判断文件是否存在
    std::ifstream file((fileName+".txt").c_str());
        if (file.is_open()){//如果被打开说明文件存在
            //std::cout<<"Error! The file already exists\n";
            return true;
        }
    return false;
}
bool checkFrame(int frame){
    if (checkFile("frame_"+std::to_string(frame))){
        return true;
    }else{
        return false;
    }
}
HANDLE getConsoleHandle(){
    static HANDLE h=GetStdHandle(STD_OUTPUT_HANDLE);
    return h;
}
void setCursorVisible(bool visible){
    HANDLE h=getConsoleHandle();
    CONSOLE_CURSOR_INFO info;
    GetConsoleCursorInfo(h,&info);
    info.bVisible=visible;
    SetConsoleCursorInfo(h,&info);
}
//代码复用 来自software/JSDrawingV0.25.7.1.cpp
void display(const std::vector<std::vector<bool>> & map) {
    //此段一部分来自旧项目 一部分来自DeepSeekV4Pro
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);//通过GetStdHandle获取一个句柄
    int height=map.size()-1;
    int width=map[1].size()-1;
    for (int i=1;i<=height;i++){
        std::wstring row;
        row.reserve((size_t)width*2);
        for (int j=1;j<=width;j++){
            row+=map[i][j]?L'■':L'□';
            row+=L' ';
        }
        DWORD dwWritten;
        WriteConsoleOutputCharacterW(hConsole,row.c_str(),(DWORD)row.size(),{0,(SHORT)(i-1)},&dwWritten);
    }
}
//代码复用:来自ca/main.cpp
std::vector<std::vector<bool>> getMap(int frame){
    std::vector<std::vector<bool>> map;
    std::ifstream file(("frame_"+std::to_string(frame)+".txt").c_str());
    std::string getWidth="";
    std::getline(file,getWidth);
    int width=std::stoi(getWidth);
    std::string readString="";
    std::getline(file,readString);            //读取长宽后记得显式分配内存
    map.resize(readString.size()/width+1);
    for (int i=1;i<=readString.size()/width;i++){
        map[i].resize(width+1);
    }
    for (int i=1;i<=readString.size()/width;i++){
        for (int j=1;j<=width;j++){
            if (readString[(i-1)*width+j-1]=='0'){
                map[i][j]=0;
            }else{
                map[i][j]=1;
            }
        }
    }
    return map;
}
bool is_digit(std::string str){
    for (int i=0;i<str.size();i++){
        if (!std::isdigit(str[i])){
            return false;
        }
    }
    return true;
}
int main(){
    SetConsoleOutputCP(CP_UTF8);      
    SetConsoleCP(CP_UTF8);
    std::string projectName="";
    std::cout<<"请输入项目名:";
    std::cin>>projectName;
    std::cout<<"\n";
    if (!fs::exists(projectName)){
        std::cout<<"路径不存在或无法打开\n";
        system("pause");
        return 0;
    }
    fs::current_path(projectName);
    int sleep_ms=5;
    std::cout<<"操作指引:\n";
    std::cout<<"输入view a b(int),将会从frame_a放映至frame_b(frame_a<frame_b)\n";
    std::cout<<"输入set a以设置播放frame的等待时间(控制放映速度 单位:ms)\n";
    std::cout<<"输入exit退出程序\n";
    std::string inputCommand="";
    while (true){
        std::cout<<">>";
        std::cin>>inputCommand;
        if (inputCommand=="exit"){
            system("pause");
            return 0;
        }else if (inputCommand=="view"){
            int frame_a=0;
            int frame_b=0;
            std::string input_frame_a;
            std::string input_frame_b;
            std::cin>>input_frame_a>>input_frame_b;
            if ((!is_digit(input_frame_a))||(!is_digit(input_frame_b))){
                std::cout<<"输入不是阿拉伯数字\n";
            }else{
                frame_a=std::stoi(input_frame_a);
                frame_b=std::stoi(input_frame_b);
                if (frame_a>=frame_b){
                    std::cout<<"输入数字不合法\n";
                }
                if (!checkFrame(frame_a)){
                    std::cout<<"无法打开frame_a\n";
                }
                if (!checkFrame(frame_b)){
                    std::cout<<"无法打开frame_b\n";
                }
                setCursorVisible(false);
                for (int i=frame_a;i<=frame_b;i++){
                    Sleep(sleep_ms);
                    display(getMap(i));
                }
                setCursorVisible(true);//散场后还回来
                system("cls");
            }
            
        }else if(inputCommand=="set"){
            std::string input_sleep_ms="";
            std::cin>>input_sleep_ms;
            if (!is_digit(input_sleep_ms)){
                std::cout<<"输入不是阿拉伯数字\n";
            }else{
                sleep_ms=std::stoi(input_sleep_ms);
                if (sleep_ms<0){
                    std::cout<<"等待时间不能小于0ms\n";
                    sleep_ms=5;
                }else{
                    std::cout<<"间隔已经设为"<<sleep_ms<<"ms\n";
                }
            }
        }else{
            std::cout<<"未知命令\n";
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    system("pause");
    return 0;
}
