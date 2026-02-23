#!/bin/sh
ffmpeg2theora --audiobitrate $1 --endtime $2 --novideo -o $3/$4_audio_$1kbs.ogv --optimize --no-skeleton $3/$5
