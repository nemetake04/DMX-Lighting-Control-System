#include <basicMPU6050.h>

#include <ArduinoOSCWiFi.h>
#include "config/config.h"

#include "IMUManager.h"

// ジャイロ情報の構造体
// グローバル変数は構造体にしてまとめて管理すると良い
// 構造体には以下の形で参照できます
// 構造体の名前.変数名
// 例 gyro.AcX

// AcX, AcY, AcZ
// GyX, GyY, GyZ
IMUData gyro = {
                  0, 0, 0,
                  0, 0, 0
                };

basicMPU6050<> imu;

int status = WL_IDLE_STATUS;

// 基本
// Arduinoは2つの関数があります
// setup() と loop()


/**
  * Arduino起動時に1度だけ実行
  * 初期化などで使用
  */
void setup() {

  // Start console
  Serial.begin(38400);

  // WiFi接続
  connectWiFi();

  // ジャイロセンサの初期化
  initGyro();
}

/**
  * main関数的な役割
  * setup()実行後に一定の周期で呼び出される
  * loop()の中はシンプルにする
  * 自分で関数を定義することで、全体処理を把握しやすくなる
  * 気になったら、関数の中身を見てみる
  * 全体 -> 詳細 の流れ
  * 関数化するメリット
  * 1行コメントアウトするだけで、実行/無視できる
  * デバッグ作業等でラク
  */
void loop() {

  // OSCWiFi更新
  OscWiFi.update();

  // ジャイロ情報を読み取り
  readGyro(gyro);

  // ジャイロ情報を送信
  sendOSC(gyro);

  // 送信間隔を調整 (ms)
  delay(50);

}

// --- 自分で定義した関数 ---

/**
  * WiFiに接続する
  */
void connectWiFi() {
  // WiFi.h は標準ライブラリです
  // include無しで使えます

  // WiFi機能が使えるか確認
  // Arduino R4 WiFiはWiFiモジュールを搭載しているため
  // WiFi機能が使用可能
  if (WiFi.status() == WL_NO_SHIELD) {
    Serial.println("WiFi shield not present");
    exit(0);
  }

  int timeOut = 0;

  // WiFiに繋がってるか確認
  while (status != WL_CONNECTED) {
    Serial.print("Attempting to connect to open SSID : ");
    Serial.println(WIFI_SSID);
    
    // Q1. WiFiに接続
    // SSID, Passは次のように参照してください
    // WIFI_SSID, WIFI_PASSWORD
    // ヒント 以下の書き方を参考
    // https://docs.arduino.cc/retired/library-examples/wifi-library/WiFiWebServer/
    // Please answer the question
    status = WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    // wait 10 seconds for connection
    delay(5000);

    timeOut++;

    // 10回以上失敗したら強制終了
    if (timeOut > 10) {
      Serial.println("Could not connect to Wi-Fi");
      exit(0);
    }
  }

  Serial.println("You're connected to the network");
  printCurrentNet();
  printWifiData();
}

/**
  * ジャイロセンサを初期化する
  */
void initGyro() {
  // ジャイロセンサ MPU6050 
  // Q2. 初期化 
  // ヒント basicMPU6050ライブラリの開発コードを見てみましょう
  // examples/output/output.inoを参照してください
  // https://github.com/RCmags/basicMPU6050/tree/main
  // Please answer the question
  imu.setup();

  // Q3. ジャイロの誤差を補正
  // Please answer the question
  imu.setBias();
}

/**
  * ジャイロ情報を取得する
  */
void readGyro(IMUData &imu_data) {
  // Q4. ジャイロ情報を更新
  // ヒント basicMPU6050ライブラリの開発コードを見てみましょう
  // examples/output/output.inoを参照してください
  // https://github.com/RCmags/basicMPU6050/tree/main
  // Please answer the question
  imu.updateBias();

  // Q5. 加速度Xを取得して、引数imu_dataのAcXに格納してください
  // Please answer the question
  imu_data.AcX = imu.ax();

  // 補足 
  // &imu_dataは参照,アドレス渡しなので、
  // readGyro(gyro)のgyroに直接、値が入ることになる
  // 参考 https://qiita.com/RuthTaro/items/f35c3a26779c0ca1a41a

  // Q6. 加速度Yを取得して、引数imu_dataのAcYに格納してください
  // Please answer the question
  imu_data.AcY = imu.ay();

  // テスト表示
  Serial.print("AcX : ");
  // Q7. 加速度Xを表示
  Serial.print(imu_data.AcX);

  // Q8. 加速度Yを表示
  Serial.print(" AcY : ");
  Serial.println(imu_data.AcY);

  // 大体 -0.5 ~ 0.5の範囲で値が出力されます
}

/**
  * データをOSCで送信する
  */
void sendOSC(IMUData &imu_data) {
  String str_data = "";

  str_data =String(imu_data.AcX) + " " + String(imu_data.AcY);

  // Q9. 送信
  // メッセージ名は /data にしてください
  // ホスト, 送信ポートは TARGET_IP, TARGET_PORT を使用
  // 送信データは str_data を送信
  // ヒント 以下のREADMEの APIs　または Usage を見てみてください
  // https://github.com/hideakitai/ArduinoOSC
  // Please answer the question
  OscWiFi.send(TARGET_IP, TARGET_PORT, "/data", str_data);

  // 補足
  // OSCデータとは
  // 電子楽器用の通信方法
  // Maxもこの方法でデータを受信
  // 参考 https://qiita.com/generosity_honda/items/904aaeb382f6496ab920
  // 形式　データをスラッシュから始まるメッセージ名でまとめる事が可能
  // 例 /data 0.5 0.8
}

/**
  * Arduino側のネットワーク情報を表示
  */
void printWifiData() {

  // print your WiFi shield's IP address:

  IPAddress ip = WiFi.localIP();

  Serial.println("");
  Serial.println("===== Wi-Fi Information =====");
  Serial.print("Arduino's IP Address: ");
  Serial.println(ip);

  // print your MAC address:

  byte mac[6];

  // MACアドレス
  // 電子機器自体の持つ固有のアドレス
  // IPアドレスはWiFiによって変化するが
  // MACアドレスはその機械で必ず同じ
  WiFi.macAddress(mac);

  Serial.print("MAC address: ");
  for (int i = 5; i >= 0; i--) {
    Serial.print(mac[i], HEX);
    if (i > 0) {
      Serial.print(":");
    }
  }

  // print your subnet mask:
  IPAddress subnet = WiFi.subnetMask();

  Serial.print("NetMask: ");
  Serial.println(subnet);

  // print your gateway address:
  IPAddress gateway = WiFi.gatewayIP();

  Serial.print("Gateway: ");
  Serial.println(gateway);
}

/**
  * 接続先のWiFiネットワーク情報を表示
  */
void printCurrentNet() {

  Serial.println("");
  Serial.println("===== Current Network Info =====");

  // print the SSID of the network you're attached to:
  // WiFiの名前
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());

  // print the MAC address of the router you're attached to:
  // ルーターのMACアドレス
  byte bssid[6];
  WiFi.BSSID(bssid);
  Serial.print("BSSID: ");

  for (int i = 5; i >= 0; i--) {
    Serial.print(bssid[i], HEX);
    if (i > 0) {
      Serial.print(":");
    }
  }

  // print the received signal strength:
  // 信号の強度(dBm)
  long rssi = WiFi.RSSI();
  Serial.print("signal strength (RSSI):");
  Serial.println(rssi);

  // print the encryption type:
  // 暗号化のタイプ WEP/WPA/WPA2 など
  byte encryption = WiFi.encryptionType();
  Serial.print("Encryption Type:");
  Serial.println(encryption, HEX);
}