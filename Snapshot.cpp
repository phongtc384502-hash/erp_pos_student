#include <iostream>
#include <string>
#include <map>
#include <vector>

using namespace std;

struct Record {
    string value;
    int timestamp;
    string node;
    bool is_deleted;
};

struct Operation {
    string type;
    string key;
    string value;
    int timestamp;
    string node;

    Operation(string t, string k, string v, int ts, string n)
        : type(t), key(k), value(v), timestamp(ts), node(n) {}
};

struct Snapshot {
    int version;
    map<string, Record> data;

    void print(string title) const {
        cout << "--- " << title << " (Version " << version << ") ---\n";
        for (map<string, Record>::const_iterator it = data.begin(); it != data.end(); ++it) {
            if (!it->second.is_deleted) {
                cout << "  " << it->first << " = " << it->second.value
                     << " (time: " << it->second.timestamp << ", node: " << it->second.node << ")\n";
            }
        }
        cout << "\n";
    }
};

Snapshot applyOperations(const Snapshot& current, const vector<Operation>& ops) {
    Snapshot next = current;
    next.version = current.version + 1;

    for (size_t i = 0; i < ops.size(); ++i) {
        const Operation& op = ops[i];
        bool hasOldData = (next.data.count(op.key) > 0);
        
        bool isNewer = false;
        if (!hasOldData) {
            isNewer = true;
        } else {
            Record oldRec = next.data[op.key];
            if (op.timestamp > oldRec.timestamp) {
                isNewer = true;
            } else if (op.timestamp == oldRec.timestamp && op.node > oldRec.node) {
                isNewer = true;
            }
        }

        if (isNewer) {
            Record newRec;
            newRec.value = (op.type == "DEL") ? "" : op.value;
            newRec.timestamp = op.timestamp;
            newRec.node = op.node;
            newRec.is_deleted = (op.type == "DEL");
            next.data[op.key] = newRec;
        } else {
            cout << "[XUNG DOT] Bo qua lenh '" << op.type << " " << op.key 
                 << "' tu " << op.node << " (time " << op.timestamp << " cu hon)\n";
        }
    }

    return next;
}

int main() {
    vector<Snapshot> history;

    Snapshot v0;
    v0.version = 0;
    history.push_back(v0);

    vector<Operation> ops_A;
    ops_A.push_back(Operation("SET", "ten_nhom", "Nhom 5", 10, "May_A"));
    ops_A.push_back(Operation("SET", "trang_thai", "Dang lam", 12, "May_A"));
    Snapshot v1 = applyOperations(history.back(), ops_A);
    history.push_back(v1);
    history.back().print("Sau thao tac May A");

    vector<Operation> ops_B;
    ops_B.push_back(Operation("SET", "ten_nhom", "Nhom 99", 8, "May_B"));
    ops_B.push_back(Operation("SET", "trang_thai", "Hoan thanh", 12, "May_B"));
    ops_B.push_back(Operation("SET", "diem", "10", 15, "May_B"));
    Snapshot v2 = applyOperations(history.back(), ops_B);
    history.push_back(v2);
    history.back().print("Sau khi dong bo voi May B");

    vector<Operation> ops_Delete;
    ops_Delete.push_back(Operation("DEL", "trang_thai", "", 20, "May_A"));
    Snapshot v3 = applyOperations(history.back(), ops_Delete);
    history.push_back(v3);
    history.back().print("Sau khi xoa trang_thai");

    history[1].print("Kiem tra lai Snapshot cu");

    return 0;
}

