from pythonosc import dispatcher, osc_server
import threading

# --- 受信ハンドラ定義 ---
def handler_port1(address, *args):
    print(f"[PORT 3000] {address}: {args}")

def handler_port2(address, *args):
    print(f"[PORT 3001] {address}: {args}")

# --- ディスパッチャー設定 ---
disp1 = dispatcher.Dispatcher()
disp1.map("/data1", handler_port1)

disp2 = dispatcher.Dispatcher()
disp2.map("/data2", handler_port2)

# --- サーバー作成 ---
server1 = osc_server.ThreadingOSCUDPServer(("0.0.0.0", 3000), disp1)
server2 = osc_server.ThreadingOSCUDPServer(("0.0.0.0", 3001), disp2)

# --- 並列でサーバーを動かす ---
thread1 = threading.Thread(target=server1.serve_forever)
thread2 = threading.Thread(target=server2.serve_forever)

thread1.start()
thread2.start()

print("Listening on ports 3000(x) and 3001(y)...")

# --- 終了を待つ（Ctrl+Cで停止）---
thread1.join()
thread2.join()
