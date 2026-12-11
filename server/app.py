from flask import Flask
from flask import render_template
from flask import request
import sqlite3


app = Flask(__name__)
app.json.sort_keys = False
DB_PATH = 'metrics.db'


@app.route("/")
def hello_world():
    return render_template('index.html')

@app.route("/api/metrics", methods = ["POST"])
def resultat():
    donnees = request.get_json()
    print(donnees)

    con = sqlite3.connect(DB_PATH)
    cur = con.cursor()
    cur.execute("INSERT INTO metrics(host, timestamp, cpu, memory, disk) VALUES(?, ?, ?, ?, ?)", (donnees["host"], donnees["timestamp"], donnees["cpu"], donnees["memory"], donnees["disk"]))
    con.commit()
    con.close()

    return {"message" : "Donnees bien recues"}, 201

@app.route("/api/metrics", methods = ["GET"])
def envoie_resultat():
    con = sqlite3.connect(DB_PATH)
    con.row_factory = sqlite3.Row
    cur = con.cursor()
    cur.execute("SELECT * FROM metrics ORDER BY timestamp DESC LIMIT 20;")
    mesures = cur.fetchall()
    con.close()

    dictMesures = [dict(mesure) for mesure in mesures]

    return dictMesures, 200

def init_db():
    con = sqlite3.connect(DB_PATH)
    cur = con.cursor()
    cur.execute("CREATE TABLE IF NOT EXISTS metrics(identifiant INTEGER PRIMARY KEY, host TEXT, timestamp INTEGER, cpu REAL, memory REAL, disk REAL)")
    con.commit()
    con.close()

if __name__ == "__main__":
    init_db()
    app.run()