#!/bin/sh

echo "AUDIO 48 kb/s" 
./ffmpeg2theora_audio_kbs.sh 048 $1 $2 $3 $4

echo "AUDIO 72 kb/s" 
./ffmpeg2theora_audio_kbs.sh 072 $1 $2 $3 $4

echo "AUDIO 96 kb/s" 
./ffmpeg2theora_audio_kbs.sh 096 $1 $2 $3 $4

echo "VIDEO 1 kb/s" 
./ffmpeg2theora_video_kbs.sh 001 032 $1 $2 $3 $4

echo "VIDEO 5 kb/s" 
./ffmpeg2theora_video_kbs.sh 005 048 $1 $2 $3 $4

echo "VIDEO 10 kb/s" 
./ffmpeg2theora_video_kbs.sh 010 064 $1 $2 $3 $4

echo "VIDEO 25 kb/s" 
./ffmpeg2theora_video_kbs.sh 025 100 $1 $2 $3 $4

echo "VIDEO 50 kb/s" 
./ffmpeg2theora_video_kbs.sh 050 150 $1 $2 $3 $4

echo "VIDEO 100 kb/s" 
./ffmpeg2theora_video_kbs.sh 100 200 $1 $2 $3 $4

echo "VIDEO 200 kb/s" 
./ffmpeg2theora_video_kbs.sh 200 300 $1 $2 $3 $4

echo "VIDEO 400 kb/s" 
./ffmpeg2theora_video_kbs.sh 400 400 $1 $2 $3 $4

echo "VIDEO 800 kb/s" 
./ffmpeg2theora_video_kbs.sh 800 600 $1 $2 $3 $4
