if [ $# -ne 1 ]
then
	echo ""
	
	echo "Usage:"

	echo ""

	echo "./makeLinuxBuildNoPush.sh   version_number"

	echo ""

	echo "Example:"

	echo ""

	echo "./makeLinuxBuildNoPush.sh   17"

	echo ""

   exit
fi



folderName="Chessamphetamine_v${1}_linux"
zipName=${folderName}.zip

rm -rf $folderName

mkdir $folderName

rm -rf tempCheckout

mkdir tempCheckout


echo "Cloning..."

git clone .. tempCheckout/

cd tempCheckout


echo "Compiling..."

./hardcoreC89OptCompile.sh


echo "Generating resourceCacheFingerprint.txt ..."

find data/*.tga data/*.wav *.h *.c -type f -print0 | sort -z | xargs -0 md5sum | md5sum | sed "s/ .*//" > data/resourceCacheFingerprint.txt


echo "Generating versionNumber.txt ..."

echo -n "$1" > data/versionNumber.txt


cd ..

echo "Gathering files..."

cp tempCheckout/Chessamphetamine $folderName

cp -r tempCheckout/data $folderName

cp -r tempCheckout/settings $folderName




echo "Generating resource cache..."

cd $folderName

cp -r settings settingsClean

echo "1" > settings/maxigin_enableAutoQuit.ini
echo "1" > settings/maxigin_autoQuit.ini

./Chessamphetamine


cp settings/maxigin_resourceCache.bin settingsClean

rm -r settings

mv settingsClean settings


cd ..




echo "Zipping..."

zip -r $zipName $folderName
