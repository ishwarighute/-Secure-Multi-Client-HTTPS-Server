import requests
from concurrent.futures import ThreadPoolExecutor

URL = "https://localhost:8080"

def test_client(client_id):
    try:
        response = requests.get(URL, verify=False, timeout=15)

        print(
            f"Client {client_id}: "
            f"Status Code = {response.status_code}"
        )

    except requests.exceptions.RequestException as error:
        print(f"Client {client_id}: Failed - {error}")


def main():
    print("Starting HTTPS Multi-Client Test...")

    with ThreadPoolExecutor(max_workers=10) as executor:
        executor.map(test_client, range(1, 11))

    print("Testing Completed!")


if __name__ == "__main__":
    main()