#! /bin/bash
echo "Cleaning ..."
#make clean
rm -rf cymom/release
rm -rf cymor/release
rm -rf cymos/release
rm -rf release
rm cymo_release.pro
rm Makefile
echo "Clean DONE"
echo "Updating sources..."
svn update
echo "Update done"
echo "Configuring Project"
qmake cymo_release.pro
echo "Confige DONE"
echo "Making CYMOx"
make
echo "Make DONE"
echo "Create link to media"
ln -s /home/cymo_media ./release/media
echo "Create DONE"
echo "Full update DONE"
