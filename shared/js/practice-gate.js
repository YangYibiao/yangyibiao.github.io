(function(){
  var KEY = 'cpl_practice_unlocked';
  var HASH = '052b5ebd041dc6778ff1e045bc31ce907709e1b4650afc4e709627c84884bd16';
  try {
    if (sessionStorage.getItem(KEY) === '1') return;
  } catch (e) {}
  function sha256(ascii) {
    function rightRotate(v, a) { return (v >>> a) | (v << (32 - a)); }
    var maxWord = Math.pow(2, 32), i, j, result = '';
    var words = [], len = ascii.length * 8;
    var hash = sha256.h = sha256.h || [], k = sha256.k = sha256.k || [], pc = k.length;
    var comp = {};
    for (var c = 2; pc < 64; c++) {
      if (!comp[c]) {
        for (i = 0; i < 313; i += c) comp[i] = c;
        hash[pc] = (Math.pow(c, .5) * maxWord) | 0;
        k[pc++] = (Math.pow(c, 1 / 3) * maxWord) | 0;
      }
    }
    ascii += '\x80';
    while (ascii.length % 64 - 56) ascii += '\x00';
    for (i = 0; i < ascii.length; i++) {
      j = ascii.charCodeAt(i);
      if (j >> 8) return '';
      words[i >> 2] |= j << ((3 - i) % 4) * 8;
    }
    words[words.length] = ((len / maxWord) | 0);
    words[words.length] = (len);
    for (j = 0; j < words.length;) {
      var w = words.slice(j, j += 16), oldHash = hash;
      hash = hash.slice(0, 8);
      for (i = 0; i < 64; i++) {
        var w15 = w[i - 15], w2 = w[i - 2];
        var a = hash[0], e = hash[4];
        var temp1 = hash[7] + (rightRotate(e, 6) ^ rightRotate(e, 11) ^ rightRotate(e, 25))
          + ((e & hash[5]) ^ ((~e) & hash[6])) + k[i]
          + (w[i] = (i < 16) ? w[i] : (w[i - 16]
            + (rightRotate(w15, 7) ^ rightRotate(w15, 18) ^ (w15 >>> 3))
            + w[i - 7] + (rightRotate(w2, 17) ^ rightRotate(w2, 19) ^ (w2 >>> 10))) | 0);
        var temp2 = (rightRotate(a, 2) ^ rightRotate(a, 13) ^ rightRotate(a, 22))
          + ((a & hash[1]) ^ (a & hash[2]) ^ (hash[1] & hash[2]));
        hash = [(temp1 + temp2) | 0].concat(hash);
        hash[4] = (hash[4] + temp1) | 0;
      }
      for (i = 0; i < 8; i++) hash[i] = (hash[i] + oldHash[i]) | 0;
    }
    for (i = 0; i < 8; i++) {
      for (j = 3; j + 1; j--) {
        var b = (hash[i] >> (j * 8)) & 255;
        result += ((b < 16) ? 0 : '') + b.toString(16);
      }
    }
    return result;
  }

  var g = document.createElement('div');
  g.id = 'cpl-gate';
  g.style.cssText = 'position:fixed;inset:0;z-index:2147483647;background:#fdf6e3;display:flex;align-items:center;justify-content:center;flex-direction:column;font-family:-apple-system,"PingFang SC",sans-serif;';
  g.innerHTML = '<h2 style="color:#073642;margin:0 0 18px;font-size:26px;">🔒 请输入密码</h2>'
    + '<input id="cpl-pwd" type="password" placeholder="请输入密码" autocomplete="off" style="width:260px;padding:10px 14px;font-size:16px;border:2px solid #93a1a1;border-radius:8px;outline:none;background:#fff;"/>'
    + '<button id="cpl-go" style="margin-top:14px;padding:9px 26px;font-size:16px;background:#268bd2;color:#fff;border:none;border-radius:8px;cursor:pointer;">进入课件</button>'
    + '<div id="cpl-err" style="margin-top:12px;color:#dc322f;font-size:14px;display:none;">密码不正确，请重试</div>';
  document.body.appendChild(g);
  function tryUnlock() {
    if (sha256(document.getElementById('cpl-pwd').value) === HASH) {
      try { sessionStorage.setItem(KEY, '1'); } catch (e) {}
      g.remove();
    } else {
      var e = document.getElementById('cpl-err');
      e.style.display = 'block';
      document.getElementById('cpl-pwd').value = '';
    }
  }
  document.getElementById('cpl-go').onclick = tryUnlock;
  document.getElementById('cpl-pwd').addEventListener('keydown', function (ev) {
    if (ev.key === 'Enter') tryUnlock();
  });
  document.getElementById('cpl-pwd').focus();
})();
