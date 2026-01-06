#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <queue>
#include <list>
#include <vector>
using namespace std;

int main() {
    cout << "==========================================" << endl;
    cout << "   插队买票模拟程序 - 完整流程演示        " << endl;
    cout << "==========================================" << endl << endl;
    
    // 1. 打开输入文件
    cout << "📁 步骤1: 打开 input.txt 文件..." << endl;
    ifstream infile("input.txt");
    
    if (!infile.is_open()) {
        cout << "❌ 错误：无法打开 input.txt！" << endl;
        cout << "   请确保 input.txt 文件存在。" << endl;
        return 1;
    }
    cout << "✅ input.txt 打开成功" << endl << endl;
    
    // 2. 创建输出文件
    cout << "📁 步骤2: 创建 output.txt 文件..." << endl;
    ofstream outfile("output.txt");
    
    if (!outfile.is_open()) {
        cout << "❌ 错误：无法创建 output.txt！" << endl;
        infile.close();
        return 1;
    }
    cout << "✅ output.txt 创建成功" << endl << endl;
    
    // 3. 开始处理数据
    cout << "⚙️  步骤3: 开始处理数据..." << endl;
    cout << "------------------------------------------" << endl;
    
    int scenarioNum = 0;
    int n;
    vector<string> allOutput;  // 保存所有输出
    
    while (infile >> n && n != 0) {
        scenarioNum++;
        cout << "🔄 处理场景 #" << scenarioNum << endl;
        
        // 3.1 读取朋友组信息
        unordered_map<string, int> personToGroup;
        
        for (int groupId = 0; groupId < n; groupId++) {
            int numFriends;
            infile >> numFriends;
            for (int j = 0; j < numFriends; j++) {
                string name;
                infile >> name;
                personToGroup[name] = groupId;
                cout << "   注册: " << name << " → 组" << groupId << endl;
            }
        }
        
        // 3.2 初始化队列结构
        list<queue<string>> mainQueue;
        unordered_map<int, list<queue<string>>::iterator> groupPositions;
        vector<string> output;
        string command;
        
        // 3.3 处理命令
        int commandCount = 0;
        while (true) {
            infile >> command;
            if (command == "STOP") {
                cout << "   🛑 场景结束命令" << endl;
                break;
            }
            
            commandCount++;
            
            if (command == "ENQUEUE") {
                string name;
                infile >> name;
                
                cout << "   📝 ENQUEUE " << name;
                
                auto it = personToGroup.find(name);
                
                if (it == personToGroup.end()) {
                    // 不属于任何组
                    queue<string> newGroup;
                    newGroup.push(name);
                    mainQueue.push_back(newGroup);
                    cout << " (新组)" << endl;
                }
                else {
                    int groupId = it->second;
                    auto posIt = groupPositions.find(groupId);
                    
                    if (posIt == groupPositions.end()) {
                        // 组不在队列中
                        queue<string> newGroup;
                        newGroup.push(name);
                        mainQueue.push_back(newGroup);
                        groupPositions[groupId] = prev(mainQueue.end());
                        cout << " (组" << groupId << "的新队列)" << endl;
                    }
                    else {
                        // 组已在队列中
                        queue<string>& existingGroup = *(posIt->second);
                        existingGroup.push(name);
                        cout << " (插入组" << groupId << "的队列)" << endl;
                    }
                }
            }
            else if (command == "DEQUEUE") {
                cout << "   🎫 DEQUEUE";
                
                if (!mainQueue.empty()) {
                    queue<string>& frontGroup = mainQueue.front();
                    string frontPerson = frontGroup.front();
                    output.push_back(frontPerson);
                    
                    cout << " → " << frontPerson << endl;
                    
                    frontGroup.pop();
                    
                    if (frontGroup.empty()) {
                        // 移除空队列
                        for (auto it = groupPositions.begin(); it != groupPositions.end(); ++it) {
                            if (it->second == mainQueue.begin()) {
                                groupPositions.erase(it);
                                break;
                            }
                        }
                        mainQueue.pop_front();
                        cout << "   队列已空，移除" << endl;
                    }
                } else {
                    cout << " (队列为空)" << endl;
                }
            }
        }
        
        cout << "   场景 #" << scenarioNum << " 处理完成 (" << commandCount << "个命令)" << endl;
        
        // 3.4 保存当前场景输出
        allOutput.push_back("Scenario #" + to_string(scenarioNum));
        for (const string& name : output) {
            allOutput.push_back(name);
        }
        
        // 场景间空行
        if (infile.peek() != EOF) {
            allOutput.push_back("");
        }
        
        cout << "------------------------------------------" << endl;
    }
    
    // 4. 关闭文件
    infile.close();
    outfile.close();
    
    cout << "✅ 步骤4: 所有数据处理完成！" << endl;
    cout << "   共处理 " << scenarioNum << " 个场景" << endl << endl;
    
    // 5. 写入输出文件
    cout << "💾 步骤5: 写入 output.txt 文件..." << endl;
    if (outfile.is_open()) {
        outfile.close();
    }
    
    // 重新打开写入
    ofstream finalOut("output.txt");
    for (const string& line : allOutput) {
        finalOut << line << endl;
    }
    finalOut.close();
    
    cout << "✅ output.txt 写入成功" << endl << endl;
    
    // 6. 显示最终结果
    cout << "📄 步骤6: 显示 output.txt 内容" << endl;
    cout << "==========================================" << endl;
    
    ifstream resultFile("output.txt");
    string line;
    int lineNum = 1;
    while (getline(resultFile, line)) {
        cout << line << endl;
    }
    resultFile.close();
    
    cout << "==========================================" << endl;
    cout << "🎉 程序执行完成！" << endl;
    cout << "   文件 output.txt 已准备好下载" << endl;
    cout << "==========================================" << endl;
    
    return 0;
}
