Get-CimInstance Win32_LogicalDisk  | Select-Object VolumeName, DeviceID, Size | ConvertTo-Json
