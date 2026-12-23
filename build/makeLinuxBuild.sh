if [ $# -ne 1 ]
then
	echo ""
	
	echo "Usage:"

	echo ""

	echo "./makeLinuxBuild.sh   version_number"

	echo ""

	echo "Example:"

	echo ""

	echo "./makeLinuxBuild.sh   17"

	echo ""

   exit
fi

echo "Logging into steamcmd as a sanity check..."

steamcmd +login "jasonrohrergames" +quit


./makeLinuxBuildNoPush.sh $1

./linuxSteamPushOnly.sh $1



