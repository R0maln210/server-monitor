from flask import Flask
from flask import request

app = Flask(__name__)

@app.route("/")
def hello_world():
    return "<p>Hello, world !</p>"

@app.route("/api/metrics", methods = ["POST"])
def resultat():
    donnees = request.get_json()
    print(donnees)
    return {"message" : "Donnees bien recues"}, 201

if __name__ == "__main__":
    app.run()