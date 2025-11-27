# miniwash7_14ch_fader_ui_osc.py
import tkinter as tk
from tkinter import ttk
import serial
import time
import threading
from pythonosc import dispatcher, osc_server

DMX_UNIVERSE_SIZE = 512

# -----------------------------
# DMXコントローラー
# -----------------------------
class DMXController:
    def __init__(self, port="COM6", start_address=1, baudrate=250000):
        self.port = port
        self.start_address = start_address
        self.dmx = [0] * DMX_UNIVERSE_SIZE
        try:
            self.ser = serial.Serial(port=port, baudrate=baudrate,
                                     bytesize=8, parity='N', stopbits=2, timeout=0)
            time.sleep(0.1)
            print(f"✅ DMXポート {port} を開きました")
        except Exception as e:
            print(f"⚠ DMXポートを開けませんでした: {e}")
            self.ser = None

        self.running = True
        self.thread = threading.Thread(target=self._loop_send)
        self.thread.daemon = True
        self.thread.start()

    def _loop_send(self):
        while self.running:
            self.send_dmx()
            time.sleep(0.05)  # 20fps

    def send_dmx(self):
        if not self.ser:
            return
        try:
            self.ser.break_condition = True
            time.sleep(0.0001)
            self.ser.break_condition = False
            time.sleep(0.000012)
            frame = bytes([0]) + bytes(self.dmx)
            self.ser.write(frame)
        except Exception:
            pass

    def set_channel(self, ch, value):
        index = (self.start_address - 1) + (ch - 1)
        if 0 <= index < DMX_UNIVERSE_SIZE:
            self.dmx[index] = int(max(0, min(255, value)))

    def close(self):
        self.running = False
        if self.ser:
            self.ser.close()

# -----------------------------
# GUI
# -----------------------------
class DMXFaderUI:
    CH_LABELS_14CH = [
        "1: Pan", "2: Pan Fine", "3: Tilt", "4: Tilt Fine",
        "5: Speed", "6: Dimmer/Strobe", "7: Red", "8: Green",
        "9: Blue", "10: White", "11: Color Presets", "12: Color Speed",
        "13: Auto/Movement", "14: Reset/Maintenance"
    ]

    def __init__(self, root, controller: DMXController):
        self.root = root
        self.controller = controller
        self.root.title("Mini Wash 7 - 14CH DMX Controller")
        self.root.geometry("1100x500")
        self.root.configure(bg="#1c1c1c")

        frame = ttk.Frame(self.root)
        frame.pack(pady=20)

        self.scales = []
        for i in range(14):
            col = ttk.Frame(frame)
            col.grid(row=0, column=i, padx=5)

            label = ttk.Label(col, text=self.CH_LABELS_14CH[i], background="#1c1c1c", foreground="white")
            label.pack()

            scale = ttk.Scale(col, from_=255, to=0, orient="vertical", length=300,
                              command=lambda val, ch=i+1: self.on_fader_move(ch, val))
            scale.pack()
            self.scales.append(scale)

            val_label = ttk.Label(col, text="0", background="#1c1c1c", foreground="#00ffcc")
            val_label.pack()
            scale.val_label = val_label

        quit_btn = ttk.Button(self.root, text="終了", command=self.on_close)
        quit_btn.pack(pady=10)
        self.root.protocol("WM_DELETE_WINDOW", self.on_close)

    def on_fader_move(self, ch, val):
        v = int(float(val))
        self.controller.set_channel(ch, v)
        self.scales[ch - 1].val_label.config(text=str(v))

    def update_channel_from_osc(self, ch, val):
        self.controller.set_channel(ch, val)
        # GUIフェーダーも同期（14CH内）
        if 1 <= ch <= 14:
            self.scales[ch - 1].set(val)
            self.scales[ch - 1].val_label.config(text=str(val))

    def on_close(self):
        self.controller.close()
        self.root.destroy()

# -----------------------------
# OSC受信
# -----------------------------
def start_osc_server(ui: DMXFaderUI):
    disp = dispatcher.Dispatcher()
    # Maxから /data1 -> CH1, /data2 -> CH3
    disp.map("/data1", lambda addr, val: ui.update_channel_from_osc(1, int(val)))
    disp.map("/data2", lambda addr, val: ui.update_channel_from_osc(3, int(val)))

    server1 = osc_server.ThreadingOSCUDPServer(("0.0.0.0", 3000), disp)
    server2 = osc_server.ThreadingOSCUDPServer(("0.0.0.0", 3001), disp)
    print("Listening for OSC on ports 3000 (CH1) and 3001 (CH3)...")

    threading.Thread(target=server1.serve_forever, daemon=True).start()
    threading.Thread(target=server2.serve_forever, daemon=True).start()

# -----------------------------
# メイン
# -----------------------------
if __name__ == "__main__":
    PORT = "COM6"
    START_ADDR = 1
    ctrl = DMXController(PORT, start_address=START_ADDR)

    root = tk.Tk()
    app = DMXFaderUI(root, ctrl)

    # OSC受信開始
    start_osc_server(app)

    root.mainloop()
