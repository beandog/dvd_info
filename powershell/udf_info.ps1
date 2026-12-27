if($args.Count -eq 0) {
	$drive = "D:"
} else {
	$drive = $args[0]
}

$device = Get-CimInstance -Class Win32_CDROMDrive | Where-Object { $_.Drive -eq "$drive" }

$udf_info = new-object psobject
$udf_info | Add-Member noteproperty drive ($device.drive)
$udf_info | Add-Member noteproperty filesize ($device.Size)
$udf_info | Add-Member noteproperty volume_name ($device.VolumeName)
$udf_info | Add-Member noteproperty serial_number ($device.VolumeSerialNumber)

Write-Output $udf_info | ConvertTo-Json
