#include <WiFi.h>

/*------------------------------------------------------------
 * UART configuration
 *-----------------------------------------------------------*/
#define RXD2 16
#define TXD2 17

/*------------------------------------------------------------
 * WiFi scan configuration
 *-----------------------------------------------------------*/
#define CHANNEL 6           // WiFi channel to scan
#define SCAN_TIME_MS 30     // Scan duration for one channel (ms)

/*------------------------------------------------------------
 * Target Access Point information
 *-----------------------------------------------------------*/
// MAC addresses of the target WiFi Access Points
const char *target_mac[4] =
{
    "F4:83:CD:F0:8A:C4",
    "F4:83:CD:77:40:80",
    "34:96:72:EA:28:F0",
    "E8:48:B8:95:4D:4F"
};

// IDs corresponding to each Access Point
const int id[4] = {1, 2, 3, 4};

/*------------------------------------------------------------
 * Global variables
 *-----------------------------------------------------------*/
unsigned long lasttime = 0;
int rssi_count = 0;

/*------------------------------------------------------------
 * Check whether the scanned MAC address matches
 * one of the target Access Points.
 *
 * Parameters:
 *      mac : MAC address obtained from WiFi scan
 *      i   : Index of target AP (1 ~ 4)
 *
 * Return:
 *      AP ID if matched
 *      0 if not matched
 *-----------------------------------------------------------*/
int check_mac(const char *mac, int i)
{
    if (strcmp(mac, target_mac[i - 1]) == 0)
        return id[i - 1];

    return 0;
}

/*------------------------------------------------------------
 * Send AP ID and RSSI value through UART2.
 *
 * Data format:
 *      <id> <rssi>
 * Example:
 *      2 -63
 *-----------------------------------------------------------*/
void send_data(int id, int rssi)
{
    char buffer[50];
    snprintf(buffer, sizeof(buffer), "%d %d", id, rssi);
    Serial2.println(buffer);
}

void setup()
{
    // Debug UART
    Serial.begin(115200);

    // UART used to communicate with another ESP32
    Serial2.begin(115200, SERIAL_8N1, RXD2, TXD2);

    // Configure ESP32 as WiFi Station
    WiFi.mode(WIFI_STA);

    // Disconnect from any previously connected AP
    WiFi.disconnect();

    delay(100);

    Serial.println("Start scanning WiFi...");
}

void loop()
{
    // Scan only one WiFi channel to improve scanning speed.
    int network_count = WiFi.scanNetworks(
        false,          // async = false
        false,          // show hidden AP = false
        false,          // passive scan = false
        SCAN_TIME_MS,   // scan time
        CHANNEL,        // target channel
        nullptr,
        nullptr);

    // If at least one WiFi network is found
    if (network_count > 0)
    {
        // Traverse all scanned WiFi networks
        for (int j = 0; j < network_count; j++)
        {
            // Compare the scanned MAC with all target APs
            for (int i = 1; i <= 4; i++)
            {
                int ap_id = check_mac(WiFi.BSSIDstr(j).c_str(), i);

                // Target AP found
                if (ap_id != 0)
                {
                    rssi_count++;

                    // Send AP ID and RSSI to another ESP32
                    send_data(ap_id, WiFi.RSSI(j));
                }
            }
        }
    }

    // Release memory allocated by WiFi scan
    WiFi.scanDelete();
}