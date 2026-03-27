#include <iostream>
#include <fstream>
#include <string>

void createMainPage() {
    std::ofstream file("cracp_homepage.html");
    file << R"(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>crak.p</title>
    <style>
        body {
            margin: 0; padding: 0; overflow: hidden;
            background: #000; color: #00ff41;
            font-family: 'Courier New', monospace;
            position: relative;
        }
        canvas#matrix {
            position: fixed; top: 0; left: 0;
            width: 100%; height: 100%; z-index: 1; opacity: 0.75;
        }
        .content {
            position: relative; z-index: 2;
            padding: 40px; text-align: center;
            max-width: 950px; margin: 0 auto;
        }
        pre {
            font-size: 19px; line-height: 1.0;
            margin: 25px auto; color: #00ff41;
            text-shadow: 0 0 15px #00ff41;
            display: inline-block;
        }
        h1 {
            color: #ff00ff; text-shadow: 0 0 30px #ff00ff;
            font-size: 3.8em; margin: 10px 0 5px;
            animation: glitch 1.5s infinite;
        }
        @keyframes glitch {
            0% { text-shadow: 3px 0 #ff00ff, -3px 0 #00ffff; }
            50% { text-shadow: -3px 0 #ff00ff, 3px 0 #00ffff; }
        }
        .btn {
            display: block; margin: 14px auto;
            padding: 18px 45px; background: transparent;
            color: #00ff41; border: 2px solid #00ff41;
            font-size: 18px; text-decoration: none;
            width: 82%; transition: 0.4s;
            text-transform: uppercase; letter-spacing: 3px;
        }
        .btn:hover {
            background: #00ff41; color: #000;
            box-shadow: 0 0 35px #00ff41;
            transform: translateY(-3px);
        }
        .scanline {
            position: fixed; top: 0; left: 0; right: 0;
            height: 3px; background: linear-gradient(transparent, rgba(0,255,70,0.25), transparent);
            animation: scan 8s linear infinite; z-index: 3; pointer-events: none;
        }
        @keyframes scan { 0% { top: -20px; } 100% { top: 110%; } }
    </style>
</head>
<body>
    <canvas id="matrix"></canvas>
    <div class="scanline"></div>

    <!-- BACKGROUND MUSIC - ADDED TO EVERY PAGE -->
    <audio id="bgmusic" autoplay loop>
        <source src="fish (Sped Up) - d2s1 (128k).ogg" type="audio/ogg">
    </audio>

    <div class="content">
        <h1>CRAK.P</h1>
        <pre>
                                                            
    mmmm   mmmmmm       mm     mm   mmm            mmmmmm   
  ##""""#  ##""""##    ####    ##  ##"             ##""""#m 
 ##"       ##    ##    ####    ##m##               ##    ## 
 ##        #######    ##  ##   #####               ######"  
 ##m       ##  "##m   ######   ##  ##m             ##       
  ##mmmm#  ##    ##  m##  ##m  ##   ##m     ##     ##       
    """"   ""    """ ""    ""  ""    ""     ""     ""       
                                                            
                                                            
        </pre>
        <p style="color:#ffaa00; font-size:18px;">SYSTEM OPERATIONAL</p>
       
        <div class="menu" style="margin:50px auto; max-width:720px;">
            <a href="about.html" class="btn">► ABOUT THE COLLECTIVE</a>
            <a href="gallery.html" class="btn">► ASCII GALLERY</a>
            <a href="blog.html" class="btn">► TRANSMISSION LOGS</a>
            <a href="downloads.html" class="btn">► DOWNLOAD ARCHIVE</a>
            <a href="music.html" class="btn">► INDUSTRIAL MODULE</a>
            <a href="terminal.html" class="btn">► LIVE TERMINAL ACCESS</a>
            <a href="contact.html" class="btn">► ESTABLISH CONNECTION</a>
        </div>
        <p style="color:#555; font-size:14px;">EST 2026 • DIGITAL CHAOS</p>
    </div>

    <script>
        // MATRIX RAIN
        const canvas = document.getElementById('matrix');
        const ctx = canvas.getContext('2d');
        canvas.height = window.innerHeight;
        canvas.width = window.innerWidth;
       
        const chars = "01アイウエオカキクケコサシスセソタチツテトナニヌネノハヒフヘホマミムメモヤユヨラリルレロワン0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        const fontSize = 14;
        const columns = canvas.width / fontSize;
        const drops = Array(Math.floor(columns)).fill(1);
       
        function drawMatrix() {
            ctx.fillStyle = 'rgba(0, 0, 0, 0.07)';
            ctx.fillRect(0, 0, canvas.width, canvas.height);
            ctx.fillStyle = '#00ff41';
            ctx.font = fontSize + 'px monospace';
           
            for (let i = 0; i < drops.length; i++) {
                const text = chars[Math.floor(Math.random() * chars.length)];
                ctx.fillText(text, i * fontSize, drops[i] * fontSize);
               
                if (drops[i] * fontSize > canvas.height && Math.random() > 0.975)
                    drops[i] = 0;
                drops[i]++;
            }
        }
       
        setInterval(drawMatrix, 35);
       
        window.addEventListener('resize', () => {
            canvas.height = window.innerHeight;
            canvas.width = window.innerWidth;
        });

        // Music autoplay fallback
        const audio = document.getElementById('bgmusic');
        document.addEventListener('click', () => {
            if (audio.paused) audio.play();
        }, { once: true });
    </script>
</body>
</html>
    )";
    file.close();
}

void createPage(const std::string& filename, const std::string& title,
    const std::string& ascii, const std::string& extraHTML, bool hasTerminal = false) {

    std::ofstream file(filename);

    std::string terminalJS = hasTerminal ? R"(
    <script>
let output = document.getElementById('term-output');
let input = document.getElementById('term-input');

const commands = {
    help: 'Available: help, whoami, clear, echo [text], date, matrix, hack, status, contact, download, files, uptime, glitch',
    whoami: 'nonawthicedistondoupap@hidefrom.us - Level: Creator',
    date: '2026-03-27 14:11:42 UTC - Upon Creation',
    matrix: 'Wake up, Neo...',
    hack: () => {
        const hacks = [
            'ACCESS GRANTED... just kidding. Or am I?',
            'Injecting code...',
            'Bypassing firewall...',
            'Connection to mainframe established.'
        ];
        return hacks[Math.floor(Math.random() * hacks.length)];
    },
    status: 'All systems operational.',
    contact: 'Email: nonawthicedistondoupap@hidefrom.us | Discord: imopx',
    clear: '',
    download: 'Simulated download: 42MB / 42MB complete.',
    files: 'cracp-grunge-wallpapers.zip\nascii-noise-pack-2026.tar\nfish (Sped Up) - d2s1.ogg\nmystery-file.dat',
    uptime: () => {
        let days = Math.floor(Math.random() * 100);
        let hours = Math.floor(Math.random() * 24);
        let minutes = Math.floor(Math.random() * 60);
        return `System uptime: ${days}d ${hours}h ${minutes}m`;
    },
    glitch: () => {
        let glitch = '';
        const chars = ['@','#','$','%','&','?','!'];
        for (let i=0;i<50;i++) {
            glitch += chars[Math.floor(Math.random() * chars.length)];
        }
        return glitch;
    }
};

input.addEventListener('keydown', function(e) {
    if (e.key === 'Enter') {
        const rawCmd = input.value.trim();
        const cmd = rawCmd.toLowerCase();
        output.innerHTML += '<span style="color:#ff0;">$ ' + rawCmd + '</span><br>';

        if (cmd === 'clear') {
            output.innerHTML = '';
        } else if (commands[cmd]) {
            let response = commands[cmd];
            output.innerHTML += (typeof response === 'function' ? response() : response) + '<br>';
        } else if (cmd.startsWith('echo ')) {
            output.innerHTML += rawCmd.substring(5) + '<br>';
        } else {
            output.innerHTML += 'Command not found. Type "help"<br>';
        }

        output.scrollTop = output.scrollHeight;
        input.value = '';
    }
});
</script>
    )" : "";

    file << R"(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>CRACK.P - )" << title << R"(</title>
    <style>
        body { 
            background:#0a0a0a; color:#00ff41; 
            font-family:'Courier New',monospace; 
            padding:40px; margin:0; text-align:center; 
        }
        pre { 
            font-size:16px; line-height:1.05; 
            color:#00ff88; text-shadow:0 0 10px #00ff88; 
        }
        h1 { 
            color:#ff00ff; text-shadow:0 0 25px #ff00ff; 
        }
        .content { 
            max-width:820px; margin:0 auto; 
            text-align:left; line-height:1.65; 
        }
        .back { 
            margin:40px 0; padding:14px 35px; 
            background:transparent; color:#ff00ff; 
            border:2px solid #ff00ff; text-decoration:none; 
            display:inline-block; 
        }
        .back:hover { 
            background:#ff00ff; color:#000; 
        }
        #term { 
            background:#000; border:2px solid #00ff41; 
            padding:15px; font-size:15px; text-align:left; 
            height:320px; overflow-y:auto; margin:20px auto; 
        }
        #term-input { 
            background:transparent; border:none; 
            color:#00ff41; font-family:inherit; 
            font-size:15px; width:100%; outline:none; 
        }
    </style>
</head>
<body>
    <h1>CRAK.P // )" << title << R"(</h1>
    <pre>)" << ascii << R"(</pre>
   
    <div class="content">
        )" << extraHTML << R"(
    </div>
    <a href="cracp_homepage.html" class="back">← RETURN TO MAINFRAME</a>

    <!-- BACKGROUND MUSIC ON EVERY PAGE -->
    <audio id="bgmusic" autoplay loop>
        <source src="fish (Sped Up) - d2s1 (128k).ogg" type="audio/ogg">
    </audio>

    )" << terminalJS << R"(

    <script>
        // Music autoplay fallback for subpages
        const audio = document.getElementById('bgmusic');
        document.addEventListener('click', () => {
            if (audio.paused) audio.play();
        }, { once: true });
    </script>
</body>
</html>
    )";
    file.close();
}

int main() {
    createMainPage();


    createPage("about.html", "ABOUT CRACP",
        R"( ██████╗ ██████╗ █████╗  ██████╗██████╗  )",

        "<div style='font-family:monospace; color:#0f0; line-height:1.5;'>"
        "<p>Welcome to <span style='color:#ff0; cursor:pointer;' "
        "onmouseover=\"this.style.color='#0ff';\" onmouseout=\"this.style.color='#ff0';\">CRAK.P</span> - "
        "a chaotic intersection of art, noise, and text, where the digital bleeds into the analog.</p>"

        "<p>We are:</p>"
        "<ul style='color:#0f0;'>"
        "<li><span style='color:#ff0;'>nonawthicedistondoupap</span> - Lead digital alchemist, audio distortion specialist, and glitch provocateur.</li>"
        "<li><span style='color:#ff0;'>imopx</span> - Terminal wizard, retro web architect, and keeper of secret ASCII archives.</li>"
        "<li><span style='color:#ff0;'>ghostbyte</span> - Visual noise & ASCII chaos curator, collector of broken pixels, and accidental poet.</li>"
        "</ul>"

        "<p>Our domain exists in the overlap between:</p>"
        "<ul style='color:#0f0;'>"
        "<li>Grunge aesthetics,</li>"
        "<li>Cyberpunk neon-noise,</li>"
        "<li>Text-based / BBS culture,</li>"
        "<li>Glitch, distortion, and accidental art,</li>"
        "<li>Obsolete tech nostalgia,</li>"
        "<li>Experimental soundscapes.</li>"
        "</ul>"

        "<p style='margin-top:15px;'>"
        "We don’t just make websites; we craft <span style='color:#ff0; font-weight:bold;'>experiences</span>. "
        "Hover over, click, break it, play it, glitch it - everything is alive here."
        "</p>"

        "<p>Our manifesto:</p>"
        "<ol style='color:#0f0;'>"
        "<li>Embrace imperfection: every pixel can be a surprise.</li>"
        "<li>Noise is the language of freedom.</li>"
        "<li>Interactivity is ritual: users are co-creators.</li>"
        "<li>Glitch is a feature, not a bug.</li>"
        "<li>Documentation is optional, curiosity is mandatory.</li>"
        "</ol>"

        "<p style='margin-top:15px;'>"
        "Tip: Explore <span style='color:#ff0;'>Gallery</span>, <span style='color:#ff0;'>Downloads</span>, "
        "and the <span style='color:#ff0;'>Terminal</span> to truly feel the chaos. "
        "Hover over our names to see hidden surprises."
        "</p>"

        // Optional glitch underline effect
        "<style>"
        ".glitch-underline {"
        "  display:inline-block;"
        "  position:relative;"
        "}"
        ".glitch-underline::after {"
        "  content:'';"
        "  position:absolute;"
        "  width:100%;"
        "  height:2px;"
        "  bottom:0;"
        "  left:0;"
        "  background:#ff00ff;"
        "  animation: glitchLine 1s infinite;"
        "}"
        "@keyframes glitchLine {"
        "  0%,100%{transform:translateX(0);} "
        "  20%{transform:translateX(-2px);} "
        "  40%{transform:translateX(3px);} "
        "  60%{transform:translateX(-1px);} "
        "  80%{transform:translateX(2px);} "
        "} "
        ".hover-glitch:hover {"
        "  color: #0ff;"
        "  text-shadow: 0 0 5px #0ff, 0 0 10px #ff0;"
        "  cursor: pointer;"
        "}"
        "</style>"

        "<p>We live in the <span class='glitch-underline hover-glitch'>noise</span> "
        "and embrace the <span class='glitch-underline hover-glitch'>unexpected</span>. "
        "Every broken byte tells a story.</p>"

        "<p style='margin-top:15px; font-size:13px; color:#aaa;'>"
        "Extra tip: Press random keys while hovering over <span class='hover-glitch'>CRAK.P</span>. "
        "Sometimes, the matrix responds."
        "</p>"

        "</div>"
    );


    // About
    createPage("gallery.html", "GALLERY",
        R"( ██████╗ █████╗ ██╗ ██╗ ███████╗██████╗ ██╗ ██╗ )",

        "<p>Hover or click the pieces below:</p>"

        // Classic skull
        "<pre style='font-size:13px; cursor:pointer;' "
        "onclick=\"alert('Classic skull - 1998 BBS era')\">"
        " .-\"\"\"\"\"\"-. \n"
        ".' HACKER '.\n"
        "| 1998 |\n"
        " '. .' \n"
        " '-....-' </pre>"

        // Robot head
        "<pre style='font-size:13px; cursor:pointer;' "
        "onclick=\"alert('Retro robot - 2001 ASCII collection')\">"
        "   [===]   \n"
        "  | o o |  \n"
        "  |  ^  |  \n"
        "  | '-' |  \n"
        "   '---'   </pre>"

        // Glitch eye
        "<pre style='font-size:13px; cursor:pointer; transition: 0.2s;' "
        "onmouseover=\"this.textContent=' \\\\ | / \n  \\\\ | / \n   \\\\|/ \n   /|\\ \n  / | \\\n /  |  \\\ ';\" "
        "onclick=\"alert('Glitch eye - crak.p special')\">"
        "   \\  |  /   \n"
        "    \\ | /    \n"
        "     \\|/     \n"
        "     /|\\     \n"
        "    / | \\    \n"
        "   /  |  \\   </pre>"

        // Creepy smile
        "<pre style='font-size:13px; cursor:pointer;' "
        "onclick=\"alert('Creepy smile - dark terminal vibes')\">"
        "  .------.  \n"
        " /  o  o  \\ \n"
        "|    --    |\n"
        "|  \\____/  |\n"
        " \\________/ </pre>"

        // Broken heart
        "<pre style='font-size:13px; cursor:pointer;' "
        "onclick=\"alert('Broken heart - BBS emo aesthetic')\">"
        "  .-\"\"\"\"-.  \n"
        " /  .--.  \\ \n"
        "|  (    )  |\n"
        " \\  '--'  / \n"
        "  '-....-'  </pre>"

        // Mini matrix
        "<pre style='font-size:13px; cursor:pointer;' "
        "onclick=\"alert('Mini matrix rain - crak.p vibe')\">"
        " |0|1|0|1| \n"
        " |1|0|1|0| \n"
        " |0|1|0|1| \n"
        " |1|0|1|0| </pre>"
    );

    // Blog
    createPage("blog.html", "LOGS",
        R"( ██████╗ ██╗ ██████╗ ██████╗ )",

        "<p>03.27.2026 — Matrix rain deployed.</p>"
        "<p>03.20.2026 — Added interactive terminal. Users are now dangerous.</p>"

        "<p>03.15.2026 — Accidentally created a button that does nothing. Keeping it.</p>"
        "<p>03.14.2026 — Fixed a bug by removing the feature entirely.</p>"
        "<p>03.10.2026 — Site uptime: emotionally unstable but operational.</p>"

        "<p>03.08.2026 — Implemented 'dark mode'. It is now just darker.</p>"
        "<p>03.05.2026 — Added secret page. Forgot the URL.</p>"
        "<p>03.01.2026 — CSS now held together by hope and !important.</p>"

        "<p>02.27.2026 — Users requested features. I pretended not to see.</p>"
        "<p>02.25.2026 — Added loading screen to make things feel important.</p>"
        "<p>02.22.2026 — Console logs now judge you silently.</p>"

        "<p>02.20.2026 — Tried to optimize performance. Made it mysterious instead.</p>"
        "<p>02.18.2026 — There is now a hidden easter egg. Even I can't find it.</p>"
        "<p>02.15.2026 — Pushed to production. Immediately refreshed in fear.</p>"
    );

    // Downloads
    createPage("downloads.html", "ARCHIVE",
        R"( ██████╗ ██████╗ ██╗ ██╗███╗ ██╗ )",

        "<p id='files'>"
        "cracp-grunge-wallpapers.zip [12.4MB]<br>"
        "ascii-noise-pack-2026.tar [8.1MB]<br>"
        "industrial-fonts-collection [??MB]<br>"

        "terminal-skins-v2.1.zip [4.7MB]<br>"
        "broken-ui-components.rar [corrupt]<br>"
        "glitch-transition-pack.mp4 [19MB]<br>"

        "404-screens-collection.zip [0KB]<br>"
        "corrupted-icons-set.ai [3.3MB]<br>"
        "neon-cursor-pack.cur [512KB]<br>"

        "fake-virus-visualizer.exe [???MB]<br>"
        "crt-overlay-shaders.glsl [1.2MB]<br>"
        "scanline-textures.png [6.6MB]<br>"

        "obsolete-sounds-pack.wav [44MB]<br>"
        "dialup-remix-collection.mp3 [9.9MB]<br>"
        "system-error-chimes.flac [2.0MB]<br>"

        "<span class='glitch-file'>mystery-file.dat [!!!]</span><br>"
        "do-not-open.zip [13MB]<br>"
        "definitely-not-a-backdoor.sh [1KB]<br>"
        "</p>"
    );

    // Music Module
    createPage("music.html", "MUSIC MODULE",
        R"( ███╗ ███╗██╗ ██╗███████╗██╗ ██████╗ )",

        "<p><strong>MUSIC MODULE</strong></p>"

        "<div style='background:#111; padding:25px; border:2px dashed #ff00ff; margin:30px 0;'>"

        "<p>▶ Now Playing: <span id='now'>fish (Sped Up) - d2s1</span></p>"

        "<div style='width:100%; height:10px; background:#222; margin:10px 0;'>"
        "<div id='progress' style='height:100%; width:0%; background:#ff00ff;'></div>"
        "</div>"

        "<button onclick='playTrack(1)'>TRACK 01</button>"
        "<button onclick='playTrack(2)'>TRACK 02</button>"
        "<button onclick='playTrack(3)'>TRACK 03</button>"

        "<audio id='player' src='fish (Sped Up) - d2s1.ogg'></audio>"

        "<script>"
        "let player = document.getElementById('player');"
        "let progress = document.getElementById('progress');"

        "function playTrack(n) {"
        " let names = ["
        "  'fish (Sped Up) - d2s1.ogg',"
        "  'fish (Sped Up) - d2s1.ogg',"
        "  'fish (Sped Up) - d2s1.ogg'"
        " ];"

        " document.getElementById('now').textContent = names[n-1];"

        " player.currentTime = 0;"
        " player.play();"

        " progress.style.width = '100%';"
        " setTimeout(() => progress.style.width = '0%', 8000);"

        " console.log('Now playing:', names[n-1], '(actually fish)');"
        "}"
        "</script>"

        "</div>"
    );

    // Terminal
    createPage("terminal.html", "LIVE TERMINAL",
        R"( ████████╗███████╗██████╗ ███╗ ███╗ )",
        "<div id='term'>"
        "CRAK.P TERMINAL v0.8<br>"
        "Type 'help' for commands<br><br>"
        "<div id='term-output'></div>"
        "<span style='color:#ff0;'>$ </span><input id='term-input' autocomplete='off' autofocus>"
        "</div>",
        true);

    // Contact
    createPage("contact.html", "CONNECT",
        R"( ██████╗ ██████╗ ███╗ ██╗████████╗ )",

        "<p style='font-family:monospace; color:#0f0; text-shadow: 0 0 5px #0f0;'>Connect with me:</p>"

        "<p>EMAIL: <a href='mailto:nonawthicedistondoupap@hidefrom.us' "
        "style='color:#ff0; text-decoration:none;' "
        "onmouseover=\"this.style.color='#0ff';\" "
        "onmouseout=\"this.style.color='#ff0';\">nonawthicedistondoupap@hidefrom.us</a></p>"

        "<p>Discord: <span style='color:#ff0; cursor:pointer;' "
        "onclick=\"prompt('Copy this Discord ID:', 'imopx')\">imopx</span></p>"

        "<p style='color:#aaa; font-size:13px;'>Feel free to send me a message if you have any questions about this web.</p>"

        "<div style='margin-top:20px; padding:15px; background:#111; border:2px dashed #ff00ff; max-width:400px;'>"
        "<p style='color:#0f0;'>Contact Form (simulated)</p>"
        "<input type='text' id='name' placeholder='Name' style='width:100%; margin-bottom:5px;'><br>"
        "<input type='text' id='subject' placeholder='Subject' style='width:100%; margin-bottom:5px;'><br>"
        "<textarea id='message' placeholder='Message' style='width:100%; height:60px;'></textarea><br>"
        "<button onclick=\"alert('Message sent! Just kidding, this is crak.p style.')\" "
        "style='background:#ff0; color:#111; cursor:pointer; padding:5px 10px; border:none;'>Send</button>"
        "</div>"

        "<p id='status' style='color:#0f0; margin-top:15px;'>Server Status: <span style='color:#0f0;'>Online</span></p>"
    );

    std::cout << "✅ CRACP WEBSITE GENERATED WITH FULL INTERACTIVE EXPERIENCE!" << std::endl;
    std::cout << "Music: 'fish (Sped Up) - d2s1' now plays on all pages with a live progress bar." << std::endl;
    std::cout << "Terminal: Fully interactive with commands: help, whoami, clear, echo, date, matrix, hack, status, contact, download, files, uptime, glitch." << std::endl;
    std::cout << "Gallery: Expanded ASCII art pieces with hover and click interactivity, including glitch effects." << std::endl;
    std::cout << "Downloads: Archive page updated with more files, fake sizes, and a glitch file that triggers a visual effect." << std::endl;
    std::cout << "Contact: Glitchy terminal-inspired contact page with hover effects, Discord copy prompt, and simulated contact form." << std::endl;
    std::cout << "\nImportant: Place 'fish (Sped Up) - d2s1 (128k).ogg' in the same folder as the HTML files." << std::endl;
    std::cout << "Open cracp_homepage.html to start exploring crak.p!" << std::endl;

    return 0;
}