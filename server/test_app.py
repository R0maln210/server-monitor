import app as module_app

def test_post_valide(tmp_path):
    module_app.DB_PATH = str(tmp_path / "test.db")
    module_app.init_db()
    client = module_app.app.test_client()

    reponse_post = client.post("/api/metrics", json={
        "host": "test",
        "timestamp": 1796628000,
        "cpu": 50.0,
        "memory": 25.6,
        "disk": 15.3
    })
    assert reponse_post.status_code == 201

def test_get_apres_post(tmp_path):
    module_app.DB_PATH = str(tmp_path / "test.db")
    module_app.init_db()
    client = module_app.app.test_client()

    reponse_post = client.post("/api/metrics", json={
        "host": "test",
        "timestamp": 1796628000,
        "cpu": 50.0,
        "memory": 25.6,
        "disk": 15.3
    })
    reponse_get = client.get("/api/metrics")
    mesures = reponse_get.get_json()
    assert reponse_get.status_code == 200
    assert reponse_post.status_code == 201
    assert len(mesures) == 1
    assert mesures[0]["host"] == "test"

def test_limite_20_mesures(tmp_path):
    module_app.DB_PATH = str(tmp_path / "test.db")
    module_app.init_db()
    client = module_app.app.test_client()
    for i in range(25):
        client.post("/api/metrics", json={
            "host": "test",
        "timestamp": 1796628000 + i,
        "cpu": 50.0,
        "memory": 25.6,
        "disk": 15.3
        })
        reponse_get = client.get("/api/metrics")
    mesures = reponse_get.get_json()
    assert len(mesures) == 20