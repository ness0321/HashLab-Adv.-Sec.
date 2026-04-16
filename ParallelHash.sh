#!/usr/bin/env bash

end_time () {

	DEND=$(date +%s)
	ELAPSED=$(( DEND - DSTART ))
	MINS=$(( ELAPSED / 60 ))
	echo "Total elapsed time was $ELAPSED seconds (~$MINS minutes)."
	echo

}

# from https://stackoverflow.com/questions/12771909/bash-using-trap-ctrlc
ctrl_c () {
	echo "Caught control-C! Trying to kill any running smhashers..."
	killall -u $USER smhasher
	sleep 5
	echo "Listing any running smhashers (if any are listed here, kill them manually):"
	jobs -l | grep smhasher | grep -v "Terminated"
	echo "Done."
	end_time
	exit
}

# catch any control-c presses to kill bg hashers
trap ctrl_c INT

# run all hashes in parallel

HASH="StudentHash"

TESTS="Speed Avalanche BIC Cyclic TwoBytes Diff DiffDist Sparse Permutation Window Zeroes"

echo "This script will run all tests EXCEPT 'Speed' in parallel!"
echo "Tests are: $TESTS"
echo
echo "If you want to run a specific test, press ^c and instead run:"
echo "./smhasher StudentHash HASHNAME"
echo
echo "Remember to run './smhasher StudentHash Speed' when you aren't running any"
echo "other tests to get an accurate Speed result!"
echo
echo "All tests will be stored in log/TESTNAME.log"
echo 
echo "========================================================================"
echo "WARNING: These tests will SEVERELY degrade your computer's performance!"
echo "Press ^C within 5 seconds to stop the tests!"
echo "If you stop the test prematurely, run 'killall smhasher' to stop tests."
echo "========================================================================"

for i in 5 4 3 2 1
do
	echo "Starting test in $i seconds... (press ^c to abort)"
	sleep 1
done

echo "Killing any existing hashers you own..."
killall -u $USER smhasher

# create log dir if doesn't exist
mkdir -p log/

echo "Removing logs... (^c to quit)" # if they exist
rm log/*

DSTART=$(date +%s)

echo "Starting all tests..."
for TEST in $TESTS
do
	echo -n "Starting test $TEST... "
	nice -n 18 ./smhasher $HASH $TEST > log/$TEST.log &
done

echo
echo "PLEASE NOTE:"
echo "- Check files in log/ or your process list for more information."
echo "- This script will announce when all tests have completed."
echo

echo -n "Test running: "
# from https://unix.stackexchange.com/questions/225179/display-spinner-while-waiting-for-some-process-to-finish
i=1
sp="/-\|"
echo -n ' '
while grep "Running" <<< $(jobs -l) &> /dev/null
do
	printf "\b${sp:i++%${#sp}:1}"
	sleep 1
done
echo

echo -n "I *think* all jobs are complete, but let me check one more thing..."
wait
echo "Yep!"
echo 
echo "Tests complete..."
echo
end_time
