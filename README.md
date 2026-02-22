# MediVoice

MediVoice is a smart hospital alert system that converts traditional bedside alert systems into a real-time digital monitoring solution. It ensures that patient alerts are delivered instantly to the medical staff via a centralized dashboard, reducing response time and improving patient safety.

Features include real-time alerts, hardware integration with ESP32-based buttons and buzzer notifications, a professional web dashboard for visualization, mobile and web accessibility, and data tracking for hospital efficiency analysis.

Hardware setup includes an ESP32 microcontroller, push buttons for patient alerts, a buzzer for audible feedback, and a WiFi connection to send data to the server. Example pin mapping:

| Component      | Pin |
|----------------|-----|
| Button 1       | 26  |
| Button 2       | 27  |
| Button 3       | 33  |
| Button 4       | 14  |
| Buzzer         | 25  |

When a button is pressed, it triggers a beep on the buzzer and sends data to the dashboard in real-time.

The dashboard is built using HTML, CSS, JavaScript, and Socket.IO for real-time communication. It displays alerts dynamically as they occur, includes charts for visualizing alert statistics, and has a mobile responsive layout.

Tech stack:

- Frontend: HTML, CSS, JavaScript, Chart.js  
- Backend: Python, Flask, Flask-SocketIO  
- Microcontroller: ESP32  
- Communication: HTTP POST & WebSocket (Socket.IO)  

Getting started:

1. Clone the repository:
2. git clone https://github.com/<nehakumari729273-code>/MediVoice.git
cd MediVoice
2. Install Python dependencies
3. Run the Flask server
4. Connect ESP32 to WiFi and update the `serverUrl` in the ESP32 code to point to your Flask server IP.  
5. Upload ESP32 code using Arduino IDE or PlatformIO.  
6. Open `index.html` in your browser to monitor alerts in real-time. 

How it works:

1. Patient presses a bedside alert button.  
2. ESP32 sends a POST request to the Flask server with the alert information.  
3. Flask server broadcasts the alert to all connected dashboards via Socket.IO.  
4. Dashboard displays the alert and optionally triggers a sound/notification.
