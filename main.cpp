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
#include <fstream>
#include <filesystem>
#include <vector>
namespace fs=std::filesystem;
int liveNum(const std::vector <std::vector <bool>>& map,int i,int j){
    /*
    传入的ij其实是一个坐标(为啥不用pair 因为用不明白)
    我们实际传的map就是main中的map
    所以是一个长方形形状
    所以map.size()=height-1
    map[0].size()=width-1(因为是长方形 所以并不一定非要是0)
    所以我们可以用这两个数据做边界检查:0
    */
    int num=0;
    int height=map.size()-1;
    int width=map[1].size()-1;
    if (i<=0||j<=0||i>height||j>width){
        return -1;
    }else{
        if (i>1&&map[i-1][j]){
            num++;
        }
        if (i>1&&j>1&&map[i-1][j-1]){
            num++;
        }
        if (i>1&&j<width&&map[i-1][j+1]){
            num++;
        }
        if (i>1&&map[i][j-1]){
            num++;
        }
        if (j<width&&map[i][j+1]){
            num++;
        }
        if (i<height&&map[i+1][j]){
            num++;
        }
        if (i<height&&j>1&&map[i+1][j-1]){
            num++;
        }
        if (i<height&&j<width&&map[i+1][j+1]){
            num++;
        }
    }
    return num;
}
std::vector<std::vector<bool>> calculateFrame(const std::vector<std::vector<bool>> & map){
    /*
    思路:从map获取细胞分布 然后计算出的值落到tmp
    最后返回tmp
    */
    int height=map.size()-1;
    int width=map[1].size()-1;
    //获取长宽 用于图的遍历计算
    std::vector<std::vector<bool>> tmp;
    tmp.resize(height+1);
    for (int i=1;i<=height;i++){
        tmp[i].resize(width+1);
    }
    for (int i=1;i<=height;i++){
        for (int j=1;j<=width;j++){
            int nums=liveNum(map,i,j);
            if (map[i][j]){
                if (nums<2){
                    tmp[i][j]=0;
                }else if (nums>3){
                    tmp[i][j]=0;
                }else{
                    tmp[i][j]=1;
                }
            }else{
                if (nums==3){
                    tmp[i][j]=1;
                }
            }
        }
    }
    return tmp;
}//TODO
bool is_digit(std::string str){
    for (int i=0;i<str.size();i++){
        if (!std::isdigit(str[i])){
            return false;
        }
    }
    return true;
}
void saveFrame(const std::vector<std::vector<bool>> & map,int frame){
    std::ofstream file(("frame_"+std::to_string(frame)+".txt").c_str());
    int height=map.size()-1;
    int width=map[1].size()-1;
    file<<std::to_string(width);
    std::string addString="";
    for (int i=1;i<=height;i++){
        for (int j=1;j<=width;j++){
            addString+=std::to_string(map[i][j]);
        }
    }
    file<<"\n";
    file<<addString;
}
int count(const std::string & str){
    int count=0;
    for (int i=0;i<str.size();i++){
        if (str[i]=='1'){
            count++;
        }
    }
    return count;
}
int main(){
    SetConsoleOutputCP(CP_UTF8);      
    SetConsoleCP(CP_UTF8);    
    std::string projectName="";
    std::cout<<"请输入项目名:";
    std::cin>>projectName;
    std::cout<<"\n";
    fs::create_directories(projectName);
    fs::current_path(projectName);
    int frameNum=0;
    std::string input_frameNum="";
    std::cout<<"请输入frame数:";
    std::cin>>input_frameNum;
    std::cout<<"\n";
    if (!is_digit(input_frameNum)){
        std::cout<<"输入不是阿拉伯数字\n";
        system("pause");
        return 0;
    }
    frameNum=std::stoi(input_frameNum);
    if (frameNum<=0){
        std::cout<<"输入数字不合法\n";
        system("pause");
        return 0;
    }
    int width=25;
    int height=40;
    std::string input_importChoice="";
    int importChoice;//0随机生成 1外部导入
    std::vector <std::vector <bool>> map; 
    std::cout<<"请选择初始化frame_0方式(0随机生成/1外部导入):";
    std::cin>>input_importChoice;
    if (!is_digit(input_importChoice)){
        std::cout<<"输入不是阿拉伯数字\n";
        system("pause");
        return 0;
    }
    importChoice=std::stoi(input_importChoice);
    if (importChoice!=0&&importChoice!=1){
        std::cout<<"输入不是0或1\n";
        system("pause");
        return 0;
    }else{
        std::cout<<"\n";
    }
    std::string str="";
    if (importChoice==1){
        std::string fileName;
        std::cout<<"请输入文件的路径:";    
        std::cin>>fileName;
        std::cout<<"\n";
        std::ifstream file(fileName.c_str());
        if (!file.is_open()){
            std::cout<<"无法打开文件\n";
            return 0;
            system("pause");
        }else{
            std::string getWidth="";
            std::getline(file,getWidth);
            width=std::stoi(getWidth);
            std::string readString="";
            std::getline(file,readString);
            //读取长宽后记得显式分配内存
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
        }
        
    }else{//随机生成
        std::string input_height="";
        std::string input_width="";
        std::cout<<"请输入frame的宽度:";
        std::cin>>input_width;
        if (!is_digit(input_width)){
            std::cout<<"输入不是阿拉伯数字\n";
            system("pause");
            return 0;
        }
        width=std::stoi(input_width);
        std::cout<<"\n";
        std::cout<<"请输入frame的高度:";
        std::cin>>input_height;
        std::cout<<"\n";
        if (!is_digit(input_height)){
            std::cout<<"输入不是阿拉伯数字\n";
            system("pause");
            return 0;
        }
        height=std::stoi(input_height);
        map.resize(height+1);
        for (int i=1;i<=height;i++){
            map[i].resize(width+1);
        }
        int percent;
        std::string input_percent;
        std::cout<<"请输入随机概率百分比(0~100的整数):";
        std::cin>>input_percent;
        std::cout<<"\n";
        if (!is_digit(input_percent)){
            std::cout<<"输入不是阿拉伯数字\n";
            system("pause");
            return 0;
        }
        percent=std::stoi(input_percent);
        if (percent>100||percent<0){
            std::cout<<"输入数字不合法\n";
            system("pause");
            return 0;
        }
        //读取frame的宽高
        //这里有坑:沟槽的height和width要+1 因为第0格不存东西
        srand(time(0));
        for (int i=1;i<=height;i++){
            for (int j=1;j<=width;j++){
                //rand()%100+1 分析源码，易知rand()%100的取值范围为0~99 则rand()%100+1的取值范围为1~100
                if ((rand()%100+1)<=percent){
                    str+='1';
                    map[i][j]=1;
                }else{
                    str+='0';
                    map[i][j]=0;
                }
                //map[i][j]=rand()%100;
            }
        }      
    }
    std::cout<<"alive:"<<count(str)<<"\n";
    std::cout<<"all:"<<str.size()<<"\n";
    saveFrame(map,0);
    //计算部分逻辑
    for (int frame=1;frame<=frameNum;frame++){
        if (frame%50==0){
            std::cout<<"已经计算"<<frame<<"frame\n";
        }
        map=calculateFrame(map);
        saveFrame(map,frame);
    }
    std::cout<<"最后一个frame:\n";
    for (int i=1;i<=height;i++){
        for (int j=1;j<=width;j++){
            if (map[i][j]){
                std::cout<<"■";
            }
            if (!map[i][j]){
                std::cout<<"□";
            }
            std::cout<<" ";
            
        }
        std::cout<<"\n";
    }
    system("pause");
    return 0;  
} 