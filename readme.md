# Cellular-Automata
## 一.这是什么?
>这是一个**基于C++** 的命令行项目。用于模拟细胞自动机。使用了[Conway's Game of Life - Wikipedia](https://en.wikipedia.org/wiki/Conway%27s_Game_of_Life)的规则。我希望从编写这个项目的经历中获得宝贵的开发经验。所以,欢迎留下宝贵的建议!
## 二.如何运行?
首先,请确保您使用**Windows系统**(因为此项目使用了windows.h中的部分函数,并且 **现版本缺少跨平台支持** )。其次,确保电脑中已经安装**Git**。
然后,按下**Win+R** ,输入**cmd**,运行如下命令。
```cmd
git clone https://github.com/Greenchannel/Cellular-automata.git
cd Cellular-automata
```
然后,编译**main.cpp**和**view.cpp**,产生并运行**main.exe**和**view.cpp**即可使用。
## 三.代码讲解
这个项目可以分为几个部分:
- 预处理部分(main.cpp)
- 计算部分(main.cpp)
- 输出部分(view.cpp)
### 1.预处理部分
>因为预处理这部分的代码较为简单,所以,我认为并没有讲解的必要,我会跳过这部分的讲解。
### 2.计算部分
下面是计算部分的循环,逻辑非常易懂。逐帧渲染,每隔10帧输出当前进度,然后调用**calculateFrame**计算。最后存回map。
```C++
for (int frame=1;frame<=frameNum;frame++){
        if (frame%10==0){
            std::cout<<"已经计算"<<frame<<"frame\n";
        }
        map=calculateFrame(map);
    }
```
**calculateFrame**函数的具体实现如下。使用了康威生命游戏的规则:
- 每个细胞有两种状态-存活或死亡,每个细胞与以自身为中心的周围八格细胞产生交互(如图,黑色为存活,白色为死亡)
- 当前细胞为存活状态时,当周围的存活细胞低于2个时(不包含2个),该细胞变成死亡状态。(模拟生命数量稀少)
- 当前细胞为存活状态时,当周围有2个或3个存活细胞时,该细胞保持原样。
- 当前细胞为存活状态时,当周围有超过3个存活细胞时,该细胞变成死亡状态。(模拟生命数量过多)
- 当前细胞为死亡状态时，当周围有3个存活细胞时，该细胞变成存活状态。(模拟繁殖)
该函数使用**liveNum**函数获取周围存活细胞数量。
```C++
std::vector<std::vector<bool>> calculateFrame(const std::vector<std::vector<bool>> & map){
    int height=map.size()-1;
    int width=map[1].size()-1;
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
}
```
如下,**liveNum函数**的实现非常简单,只是在判断条件,然后计算存活细胞数量。C++有短路求值,所以这段代码并不会访问非法内存。
>什么是短路求值机制?例如,if (a&&b),当a不满足条件时,b就不会被执行。
>在这段代码中,我提前对边界做了检查,所以越界坐标不会被访问。
```C++
int liveNum(const std::vector <std::vector <bool>>& map,int i,int j){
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
```
### 3.输出部分
>此项目原本使用system("cls")进行屏幕刷新,现方案为神秘免费模型Ox Alpha生成。而且,此程序似乎并没有讲解的必要。
## AI辅助成分：
- DeepSeek V4 Flash/DeepSeek V4 Pro:答疑/代码问题排查
- Ox Alpha:辅助生成输出部分逻辑(view.cpp)
## 最后
这段代码只是一个初学者拙劣的作品,如果您有好的建议,欢迎与我联系!