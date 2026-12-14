#!/usr/bin/env bash

# One delivery route, repeated until Ctrl-C. Works with macOS Bash 3.2.
export LC_ALL=C
if [[ ! -t 1 || ${TERM:-} == dumb ]]; then
    echo 'Please run this in an ANSI terminal.' >&2
    exit 1
fi

parcels=(103 79 88 88 83 117 73 66 88 27 89 94 71 30 89)
sled=(
    '          __                 \  /'
    '       .-`  \               _\/_/ '
    '      * /____\             ( oo )'
    '  .---. (o o )              \_  \@'
    ' /+ +  \{ ~ }_/   __     __ / `-"'
    ' \______\___/____/ /----/  V  /'
    '  \______________/      \____/'
    '  _|__________|__J      / / \ \'
)
tree=('   *   ' '  /_\  ' ' /o_*\ ' '/_o__o\' '   |   ')
reset=$'\033[0m'
red=$'\033[1;91m'
gold=$'\033[1;93m'
green=$'\033[92m'
ice=$'\033[96m'
snow=$'\033[37m'

resize() {
    read -r rows cols < <(stty size </dev/tty)
    if (( cols < 44 || rows < 21 )); then
        echo 'Please enlarge the terminal to at least 44 x 21.' >&2
        exit 1
    fi
    width=$((cols > 100 ? 100 : cols))
    left=$(((cols - width) / 2))
    top=$(((rows - 21) / 2))
}

# Clip ASCII sprites at both edges, then append to a single frame buffer.
draw() {
    local x=$1 y=$2 color=$3 text=$4 pos
    (( x < width && x + ${#text} > 0 )) || return 0
    if (( x < 0 )); then
        text=${text:$((-x))}
        x=0
    fi
    printf -v pos '\033[%d;%dH' "$((top+y+1))" "$((left+x+1))"
    frame+="$pos$color${text:0:width-x}"
}

background() {
    local i j
    for ((i=0; i<32; i++)); do
        draw "$(((i*37 + tick/5 + i*i) % width))" "$(((i*13 + tick/2) % 19))" "$snow" '.'
    done
    for ((i=1; i<width-6; i+=width-9)); do
        for ((j=0; j<5; j++)); do
            draw "$i" "$((14+j))" "$green" "${tree[j]}"
        done
    done
    draw 0 19 "$ice" "$ground"
}

gift() {
    local x=$1 age=$2 code=$3 y=$((8+$2)) label
    if (( age >= 9 )); then
        draw "$((x-1))" 18 "$snow" " ' * ' "
        return
    fi
    printf -v label '%b' "\\$(printf '%03o' "$((code ^ 42))")"
    draw "$x" "$y" "$gold" '+---+'
    draw "$x" "$((y+1))" "$gold" "| $label |"
    draw "$x" "$((y+2))" "$gold" '+---+'
}

resize
trap 'printf "\033[0m\033[?25h\033[?1049l"' EXIT
trap 'exit 0' INT TERM HUP
trap 'resize' WINCH
printf '\033[?1049h\033[?25l'
printf -v ground '%100s' ''
ground=${ground// /_}
tick=0
while :; do
    for ((base=0; base<${#parcels[@]}; base+=3)); do
        # Three drops per crossing, 13 frames apart.
        for ((t=-(35*39/width+1); t<42; t++)); do
            frame=$'\033[H\033[J'
            background
            x=$((t * width / 39))
            for ((i=0; i<${#sled[@]}; i++)); do
                draw "$x" "$i" "$red" "${sled[i]}"
            done
            if (( t >= 0 && t < 39 )); then
                slot=$((t / 13))
                gift "$((slot * width / 3 + 4))" "$((t % 13))" "${parcels[base+slot]}"
            fi
            printf '%s%s' "$frame" "$reset"
            ((tick++))
            sleep 0.08
        done
    done
    # Mark the boundary between routes without showing the collected letters.
    frame=$'\033[H\033[J'
    background
    draw "$(((width-11)/2))" 9 "$gold" '*  *  *  * '
    printf '%s%s' "$frame" "$reset"
    sleep 2
done
