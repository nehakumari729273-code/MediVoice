from flask import Flask, render_template, request, jsonify
from flask_socketio import SocketIO
from deep_translator import GoogleTranslator
from gtts import gTTS
import base64, io, webbrowser

app = Flask(__name__)
app.config['SECRET_KEY'] = 'secret!'
socketio = SocketIO(app, cors_allowed_origins="*")
from flask import Flask, request


@app.route('/')
def login(): return render_template('login.html')
@app.route('/receiver')
def receiver(): return render_template('dashboard.html')
@app.route('/analytics')
def analytics(): return render_template('analytics.html')
@app.route('/history')
def history_page(): return render_template('History.html')
@app.route('/nurse')
def nurse():
    return render_template('nurse.html')


@socketio.on('send_text')
def handle_send_text(data):
    text = data.get('text','')
    patient = data.get('patient_id','ESP32')
    print("Received via socket:", data)
    socketio.emit('receive_text', {'text': text, 'patient_id': patient}, namespace='/')

LANG_CODES={"English":"en","Hindi":"hi","Spanish":"es","French":"fr","German":"de","Tamil":"ta","Bengali":"bn","Kannada":"kn",
"Telugu":"te","Malayalam":"ml","Marathi":"mr","Gujarati":"gu","Punjabi":"pa","Urdu":"ur","Arabic":"ar",
"Chinese (Simplified)":"zh-cn","Japanese":"ja","Korean":"ko","Russian":"ru","Portuguese":"pt","Italian":"it"}

@app.route('/translate', methods=['POST'])
def translate():
    data=request.get_json()
    text=data.get('text','')
    target=data.get('target','English')
    target_code=LANG_CODES.get(target,'en')
    try: translated=GoogleTranslator(source='auto', target=target_code).translate(text)
    except Exception as e: print("Translation error:", e); translated=text
    return jsonify({'translatedText': translated})

@app.route('/api/send_text', methods=['POST'])
def api_send_text():
    data=request.get_json()
    text=data.get('text','')
    patient=data.get('patient_id','unknown')
    print("API received:", data)
    socketio.emit('receive_text', {'text': text, 'patient_id': patient}, namespace='/')
    return jsonify({'status':'ok'})

@app.route('/voices')
def voices(): return jsonify([
{"name":"en","displayName":"English"},{"name":"hi","displayName":"Hindi"},{"name":"es","displayName":"Spanish"},
{"name":"fr","displayName":"French"},{"name":"de","displayName":"German"},{"name":"ta","displayName":"Tamil"},
{"name":"bn","displayName":"Bengali"},{"name":"kn","displayName":"Kannada"},{"name":"te","displayName":"Telugu"},
{"name":"ml","displayName":"Malayalam"},{"name":"mr","displayName":"Marathi"},{"name":"gu","displayName":"Gujarati"},
{"name":"pa","displayName":"Punjabi"},{"name":"ur","displayName":"Urdu"},{"name":"ar","displayName":"Arabic"},
{"name":"zh-cn","displayName":"Chinese (Simplified)"},{"name":"ja","displayName":"Japanese"},{"name":"ko","displayName":"Korean"},
{"name":"ru","displayName":"Russian"},{"name":"pt","displayName":"Portuguese"},{"name":"it","displayName":"Italian"}])

@app.route('/tts', methods=['POST'])
def tts():
    data=request.get_json()
    text=data.get('text','')
    voiceName=data.get('voiceName','en')
    try:
        tts=gTTS(text=text, lang=voiceName)
        buf=io.BytesIO()
        tts.write_to_fp(buf)
        return base64.b64encode(buf.getvalue()).decode('utf-8')
    except Exception as e: print("TTS error:", e); return ""

if __name__=='__main__':
    print("\n--- Open in browser: http://localhost:5000/ ---\n")
    try: webbrowser.open("http://localhost:5000/") 
    except: pass
    socketio.run(app, host='0.0.0.0', port=5000, debug=True, use_reloader=False)

