# Lists every tool call in each Claude Code session for one working folder,
# and flags anything that could reach the network or name the answer key.
# Windows PowerShell 5.1. Read-only.
#
#   .\scripts\check_session_log.ps1 -Folder "C--re-relm-teardown"
#
# Claude Code keeps one .jsonl log per session under %USERPROFILE%\.claude\projects,
# in a folder named after the working directory (C:\work\labels -> C--work-labels).
# Limits: this checks tool inputs only, not tool results or the model's own text.

param(
    [Parameter(Mandatory = $true)]
    [string]$Folder,
    [string[]]$Watch = @('http', 'git ', 'curl', 'wget', 'Invoke-WebRequest', 'iwr ', 'googlesource', 'github')
)

$logDir = Join-Path $env:USERPROFILE (Join-Path ".claude\projects" $Folder)
foreach ($f in (Get-ChildItem $logDir -Filter *.jsonl | Sort-Object LastWriteTime)) {
    $counts = @{}
    $first = ""
    $hits = @()
    $n = 0
    foreach ($line in [System.IO.File]::ReadLines($f.FullName)) {
        $n = $n + 1
        if (-not $line.Contains('"tool_use"')) { continue }
        try { $o = $line | ConvertFrom-Json } catch { continue }
        if ($first -eq "") { $first = $o.timestamp }
        foreach ($b in $o.message.content) {
            if ($b.type -ne 'tool_use') { continue }
            if ($counts.ContainsKey($b.name)) { $counts[$b.name] = $counts[$b.name] + 1 } else { $counts[$b.name] = 1 }
            $s = $b.input | ConvertTo-Json -Compress -Depth 5
            $flag = ''
            foreach ($p in $Watch) { if ($s.Contains($p)) { $flag = $flag + ' ' + $p.Trim() } }
            if ($b.name -eq 'WebSearch' -or $b.name -eq 'WebFetch') { $flag = $flag + ' WEB-TOOL' }
            if ($flag -ne '') {
                $hits += ('{0,5} {1,-10}{2}  {3}' -f $n, $b.name, $flag, $s.Substring(0, [Math]::Min(100, $s.Length)))
            }
        }
    }
    "=== {0}  first tool call {1}" -f $f.Name.Substring(0, 8), $first
    foreach ($k in $counts.Keys) { "    {0,-45} {1}" -f $k, $counts[$k] }
    if ($hits.Count -eq 0) { "    no flagged calls" }
    foreach ($h in $hits) { "    FLAG $h" }
}
