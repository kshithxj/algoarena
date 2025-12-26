#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <cstdlib>
#include <algorithm>
#include <map>

#pragma comment(lib, "ws2_32.lib")

/* ================= CSS (Professional Glassmorphism) ================= */
std::string getCSS() {
    return R"(
<style>
    @import url('https://fonts.googleapis.com/css2?family=Inter:wght@300;400;600;800&display=swap');
    :root {
        --bg: #0f172a; --card-bg: rgba(30, 41, 59, 0.7);
        --accent: #38bdf8; --accent-2: #818cf8;
        --success: #22c55e; --text: #f8fafc;
    }
    body {
        margin: 0; font-family: 'Inter', sans-serif;
        background: radial-gradient(circle at top left, #1e293b, #0f172a);
        color: var(--text); min-height: 100vh;
        display: flex; align-items: center; justify-content: center;
    }
    .container { width: 100%; max-width: 700px; padding: 20px; }
    .card {
        background: var(--card-bg); backdrop-filter: blur(12px);
        -webkit-backdrop-filter: blur(12px); border: 1px solid rgba(255, 255, 255, 0.1);
        padding: 40px; border-radius: 24px;
        box-shadow: 0 25px 50px -12px rgba(0, 0, 0, 0.5);
        animation: slideUp 0.6s cubic-bezier(0.16, 1, 0.3, 1);
    }
    h1 {
        font-weight: 800; font-size: 2.2rem; text-align: center; margin-bottom: 30px;
        background: linear-gradient(to right, var(--accent), var(--accent-2));
        -webkit-background-clip: text; -webkit-text-fill-color: transparent;
    }
    form { display: grid; gap: 20px; }
    .input-group { display: flex; flex-direction: column; gap: 8px; }
    label { font-size: 0.85rem; color: #94a3b8; font-weight: 600; text-transform: uppercase; }
    select, input {
        background: rgba(15, 23, 42, 0.6); border: 1px solid rgba(255, 255, 255, 0.2);
        padding: 14px; font-size: 16px; color: white; border-radius: 12px; transition: 0.3s;
    }
    select:focus, input:focus { outline: none; border-color: var(--accent); }
    button {
        border: none; background: linear-gradient(135deg, var(--accent), var(--accent-2));
        color: white; padding: 16px; font-weight: 700; font-size: 16px;
        border-radius: 12px; cursor: pointer; transition: 0.2s; margin-top: 10px;
    }
    button:hover { transform: translateY(-2px); box-shadow: 0 10px 20px -5px rgba(56, 189, 248, 0.4); }
    .vs-badge { text-align: center; font-weight: 900; color: rgba(255,255,255,0.15); }
    .result-grid { display: grid; grid-template-columns: 1fr 1fr; gap: 15px; margin-top: 25px; }
    .stat-box {
        background: rgba(255,255,255,0.03); padding: 20px; border-radius: 16px;
        text-align: center; border: 1px solid rgba(255,255,255,0.05); position: relative;
    }
    .winner-box { border: 2px solid var(--success); background: rgba(34, 197, 94, 0.1); }
    .winner-badge {
        background: var(--success); color: white; font-size: 9px; padding: 3px 10px;
        border-radius: 20px; position: absolute; top: 8px; right: 8px; text-transform: uppercase;
    }
    .time-val { font-size: 1.6rem; font-weight: 700; display: block; margin-top: 5px; color: var(--accent); }
    .unit { font-size: 0.8rem; color: #94a3b8; }
    @keyframes slideUp { from { opacity: 0; transform: translateY(30px); } to { opacity: 1; transform: translateY(0); } }
</style>
)";
}

/* ================= ALGORITHMS ================= */
void bubbleSort(std::vector<int>& a) {
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = 0; j < a.size() - i - 1; j++)
            if (a[j] > a[j + 1]) std::swap(a[j], a[j + 1]);
}

void selectionSort(std::vector<int>& a) {
    for (size_t i = 0; i < a.size(); i++) {
        size_t m = i;
        for (size_t j = i + 1; j < a.size(); j++)
            if (a[j] < a[m]) m = j;
        std::swap(a[i], a[m]);
    }
}

int partition(std::vector<int>& a, int l, int r) {
    int p = a[r], i = l - 1;
    for (int j = l; j < r; j++)
        if (a[j] < p) std::swap(a[++i], a[j]);
    std::swap(a[i + 1], a[r]);
    return i + 1;
}

void quickSort(std::vector<int>& a, int l, int r) {
    if (l < r) {
        int pi = partition(a, l, r);
        quickSort(a, l, pi - 1);
        quickSort(a, pi + 1, r);
    }
}

long long benchmark(const std::string& algo, const std::vector<int>& base) {
    std::vector<int> a = base;
    auto start = std::chrono::high_resolution_clock::now();
    if (algo == "Bubble Sort") bubbleSort(a);
    else if (algo == "Selection Sort") selectionSort(a);
    else quickSort(a, 0, (int)a.size() - 1);
    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
}

/* ================= UTILS ================= */
std::string getParam(const std::string& req, const std::string& key) {
    size_t pos = req.find(key + "=");
    if (pos == std::string::npos) return "";
    size_t end = req.find_first_of("& ", pos);
    std::string val = req.substr(pos + key.length() + 1, end - (pos + key.length() + 1));
    // Simple URL decoding for spaces
    size_t space;
    while ((space = val.find("+")) != std::string::npos) val.replace(space, 1, " ");
    return val;
}

/* ================= MAIN ================= */
int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(18080);
    addr.sin_addr.s_addr = INADDR_ANY;
    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 5);

    std::cout << "Arena live at http://localhost:18080\n";

    while (true) {
        SOCKET client = accept(server, nullptr, nullptr);
        char buf[4096]{};
        recv(client, buf, sizeof(buf), 0);
        std::string req(buf), body;

        if (req.find("GET /battle") != std::string::npos) {
            std::string a1 = getParam(req, "a1");
            std::string a2 = getParam(req, "a2");
            int size = std::stoi(getParam(req, "size"));
            if (size > 50000) size = 50000; // Safety cap

            std::vector<int> base(size);
            for (int& x : base) x = rand() % 100000;

            long long t1 = benchmark(a1, base);
            long long t2 = benchmark(a2, base);
            std::string winner = (t1 <= t2) ? a1 : a2;

            body = "<html><head><title>Battle Result</title>" + getCSS() + "</head><body>"
                "<div class='container'><div class='card'><h1>Battle Result</h1>"
                "<div class='result-grid'>"
                "<div class='stat-box " + std::string(t1 <= t2 ? "winner-box" : "") + "'>" +
                (t1 <= t2 ? "<span class='winner-badge'>Fastest</span>" : "") + "<b>" + a1 + "</b>"
                "<span class='time-val'>" + std::to_string(t1) + " <span class='unit'>µs</span></span></div>"
                "<div class='stat-box " + std::string(t2 < t1 ? "winner-box" : "") + "'>" +
                (t2 < t1 ? "<span class='winner-badge'>Fastest</span>" : "") + "<b>" + a2 + "</b>"
                "<span class='time-val'>" + std::to_string(t2) + " <span class='unit'>µs</span></span></div>"
                "</div><div style='text-align:center; margin-top:30px;'>"
                "<p style='color:#94a3b8'>The array of " + std::to_string(size) + " elements was sorted.</p>"
                "<a href='/'><button>New Battle</button></a>"
                "</div></div></div></body></html>";
        } else {
            body = "<html><head><title>AlgoArena</title>" + getCSS() + "</head><body>"
                "<div class='container'><div class='card'><h1>AlgoArena</h1>"
                "<form action='/battle'>"
                "<div class='input-group'><label>Competitor 1</label>"
                "<select name='a1'><option>Bubble Sort</option><option>Selection Sort</option><option>Quick Sort</option></select></div>"
                "<div class='vs-badge'>— VERSUS —</div>"
                "<div class='input-group'><label>Competitor 2</label>"
                "<select name='a2'><option>Quick Sort</option><option>Selection Sort</option><option>Bubble Sort</option></select></div>"
                "<div class='input-group'><label>Input Size</label>"
                "<input name='size' type='number' value='10000' min='100' max='50000'></div>"
                "<button type='submit'>Start Performance Battle</button>"
                "</form></div></div></body></html>";
        }

        std::string res = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: " + 
                          std::to_string(body.size()) + "\r\n\r\n" + body;
        send(client, res.c_str(), (int)res.size(), 0);
        closesocket(client);
    }
}