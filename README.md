# DMX-Lighting-Control-System
DMXコントローラ・Arduino・Python を組み合わせた、 インタラクティブ照明制御システムのポートフォリオです。 本プロジェクトは、体感型アート作品やライブ演出を目的に、 音・センサー入力・UI 操作によって DMX 照明を動的制御するシステムとして設計しています。

# 🎯 Features（特徴）
Python から DMX 機器を直接制御  
USB-RS485（DMX Control / RS485 アダプタ）  
COMポート経由で DMX パケットを送信  
Arduino を使用した DMX 信号生成  
オーディオ反応・センサー入力を Arduino に渡し DMX に反映  
Arduino Uno / Uno R4 Wifi  
音と照明の同期  
sounddevice を用いてリアルタイム音量解析  
BPM や周波数帯に反応するライト演出  
ライブ・展示向けに拡張可能な構成  
UI 制御  
デモルームでの体験型インスタレーション  
複数照明のマッピング  
```
dmx-lighting-control/  
├─ README.md  
├─ python/  
│  ├─ ムービングライト操作/  
│  │ ├─ STAGE_EVOLUTION-Mini_Spot_30-/  
│  │ │ ├─ MAX-to-DMX.py  
│  │ │ └─ spot_test1.py  
│  │ └─ STAGE_EVOLUTION-MINI_WASH_7_14ch/  
│  │ └─ MINI_WASH_7_14ch.py  
│  └─ MAX-Python/  
│      ├─ MAX_py.py  
│      └─ max_to_python_light.maxpat  
└─ arduino/  
    └─ arduino_to_max/  
       ├─ arduino_to_max.ino  
       ├─ IMUManager.h  
       └─ config/  
           └─ config.h  
```
