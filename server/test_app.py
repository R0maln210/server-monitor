import app as module_app

def test_exemple(tmp_path):
    module_app.DB_PATH = str(tmp_path / "test.db")
    module_app.init_db()
    client = module_app.app.test_client()

    reponse = client.post("/api/metrics", json={
        "host": "test",
        "timestamp": 1796628000,
        "cpu": 50.0,
        "memory": 25.6,
        "disk": 15.3
    })

    assert reponse.status_code == 201