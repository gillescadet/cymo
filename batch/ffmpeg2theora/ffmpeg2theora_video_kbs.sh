#!/bin/sh
ffmpeg2theora --videobitrate $1 --width $2 --endtime $3 --noaudio --keyint 25 -o $4/$5_video_$1kbs.ogv --optimize --no-skeleton -v 0 $4/$6
