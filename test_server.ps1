$server = "https://localhost:8080"

$jobs = @()

Write-Host "Starting HTTPS Multi-Client Test..."

for ($i = 1; $i -le 10; $i++) {

    $jobs += Start-Job -ArgumentList $server, $i -ScriptBlock {

        param($url, $clientId)

        try {
            $response = Invoke-WebRequest `
                -Uri $url `
                -SkipCertificateCheck `
                -TimeoutSec 15

            "Client $clientId : Status $($response.StatusCode)"
        }
        catch {
            "Client $clientId : Failed - $($_.Exception.Message)"
        }
    }
}

$jobs | Wait-Job | Out-Null

$jobs | Receive-Job

$jobs | Remove-Job

Write-Host "Testing Completed!"