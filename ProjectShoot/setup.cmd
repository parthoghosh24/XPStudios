@ECHO off

ECHO === Initializing setting up SFML ===

IF EXIST ThirdParty\ (
	ECHO === ThirdParty Folder Exists. SFML already exists ===
) ELSE (
	:: Make directory.  Delete the downloaded zip
	ECHO === Make ThirdParty Directory ===
	MKDIR ThirdParty

	:: Change directory
	ECHO === Changing Directory to ThirdParty ===
	CD ThirdParty

	:: Download SFML.
	ECHO === Starting SFML download ===
	CURL -L -O https://www.sfml-dev.org/files/SFML-3.1.0-windows-vc17-64-bit.zip	
	ECHO === SFML download complete ===
	
	:: unzip the folder
	ECHO === Unzip the SMFL zip ===
	FOR %%i IN (*.zip) DO tar -xf "%%i"

	:: Rename the folder
	ECHO === Re name to SFML ===
	FOR /d %%D IN (*) DO (
		ren "%%D" "SFML"
	)

	:: Delete the zip files
	ECHO === Delete all zip files ===
	DEL /q /f *.zip

	ECHO ThirdParty creates.
)

PAUSE
