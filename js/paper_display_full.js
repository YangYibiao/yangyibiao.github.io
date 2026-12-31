// Render complete publication list from paper.json into #paper on pub.html
(function() {
  function confMonth(e) {
    var t = (e.tier || "") + " " + (e.publisher || "");
    var y = parseInt(e.year, 10) || 0;
    if (t.indexOf("OOPSLA") >= 0) return 10;
    if (t.indexOf("ESEC/FSE") >= 0) return (y === 2023) ? 12 : 11;
    if (t.indexOf("FSE") >= 0) return 11;
    if (t.indexOf("ASE") >= 0) return (y === 2019) ? 11 : 9;
    if (t.indexOf("ISSTA") >= 0) return 7;
    if (t.indexOf("SIGOPS ATC") >= 0) return 11;
    if (t.indexOf("USENIX ATC") >= 0) return 7;
    if (t.indexOf("ICSE") >= 0) return 5;
    if (t.indexOf("ASPLOS") >= 0) return 3;
    if (t.indexOf("SANER") >= 0) return (y === 2017) ? 2 : 3;
    if (t.indexOf("ESEM") >= 0) return (y === 2023) ? 10 : 11;
    if (t.indexOf("AAAI") >= 0) return 1;
    return 0; // Journal papers
  }

  function dateKey(e) {
    return (parseInt(e.year, 10) || 0) * 100 + confMonth(e);
  }

  function escHtml(str) {
    return String(str || "")
      .replace(/&/g, "&amp;")
      .replace(/</g, "&lt;")
      .replace(/>/g, "&gt;")
      .replace(/"/g, "&quot;");
  }

  document.addEventListener("DOMContentLoaded", function() {
    var container = document.getElementById("paper");
    if (!container) return;

    fetch("paper.json")
      .then(function(res) { return res.json(); })
      .then(function(obj) {
        obj.sort(function(a, b) { return dateKey(b) - dateKey(a); });

        var html = "";
        var lastYear = "";
        for (var i = 0; i < obj.length; i++) {
          var e = obj[i];
          var year = e.year || "";
          if (year !== lastYear) {
            html += '<tr class="year-row"><td>' + escHtml(year) + "</td></tr>";
            lastYear = year;
          }

          var authors = (e.author || []).slice();
          var corr = e.corresponding;
          for (var j = 0; j < authors.length; j++) {
            var raw = authors[j];
            var isYang = (raw === "Yibiao Yang" || raw === "Yibiao Yang*" || raw === "杨已彪" || raw === "杨已彪*");
            var bare = raw.replace(/\*$/, "");
            var isCorr = false;
            if (corr === true) {
              isCorr = isYang;
            } else if (Array.isArray(corr)) {
              isCorr = corr.indexOf(bare) >= 0;
            } else if (raw.endsWith("*")) {
              isCorr = true;
            }
            var formatted = escHtml(bare) + (isCorr ? "*" : "");
            if (isYang) {
              formatted = "<b>" + formatted + "</b>";
            }
            if (e.equal === true && j < 2) {
              formatted += "†";
            }
            authors[j] = formatted;
          }
          var authorStr = authors.join(", ");

          var primaryLink = e.doi || e.url || "";
          var titleStr = primaryLink
            ? '<a href="' + escHtml(primaryLink) + '" class="paper-title" target="_blank" rel="noopener noreferrer">' + escHtml(e.title) + "</a>"
            : '<span class="paper-title">' + escHtml(e.title) + "</span>";

          var suffix = escHtml(e.publisher) + ", " + escHtml(year);
          if (e.volume) suffix += ", Vol. " + escHtml(e.volume);
          if (e.page) suffix += ", pp. " + escHtml(e.page);

          var tierStr = "";
          if (e.tier) {
            var cls = e.tier.indexOf("CCF-A") >= 0 ? "venue-ccf-a" : "";
            tierStr = ' (<span class="' + cls + '">' + escHtml(e.tier) + "</span>)";
          }

          var awardStr = e.award
            ? ' <span class="venue-award">🏆 ' + escHtml(e.award) + "</span>"
            : "";

          // Action pills
          var actions = [];
          if (e.url && /\.pdf$/i.test(e.url)) {
            actions.push('<a href="' + escHtml(e.url) + '" class="pub-btn pub-btn-pdf" target="_blank" rel="noopener noreferrer"><i class="far fa-file-pdf"></i> PDF</a>');
          }
          if (e.doi) {
            actions.push('<a href="' + escHtml(e.doi) + '" class="pub-btn" target="_blank" rel="noopener noreferrer"><i class="fas fa-external-link-alt"></i> DOI</a>');
          }
          if (e.meta) {
            for (var key in e.meta) {
              if (Object.prototype.hasOwnProperty.call(e.meta, key) && e.meta[key]) {
                var val = e.meta[key];
                var icon = val.indexOf("github.com") >= 0 ? "fab fa-github" : "fas fa-box-open";
                actions.push('<a href="' + escHtml(val) + '" class="pub-btn" target="_blank" rel="noopener noreferrer"><i class="' + icon + '"></i> ' + escHtml(key) + "</a>");
              }
            }
          }
          if (e.defects) {
            var defLabel = e.defects_label || "Defect list";
            actions.push('<a href="' + escHtml(e.defects) + '" class="pub-btn pub-btn-defects"><i class="fas fa-bug"></i> ' + escHtml(defLabel) + "</a>");
          }

          var actionsHtml = actions.length > 0
            ? '<div class="pub-actions">' + actions.join("") + "</div>"
            : "";

          var rowClass = e.highlight === true ? "publication-row highlight" : "publication-row";
          html +=
            '<tr class="' + rowClass + '">' +
              "<td>" +
                '<p class="publication-item">' +
                  titleStr + "<br>" +
                  authorStr + "<br>" +
                  "<em>" + suffix + tierStr + awardStr + "</em>" +
                "</p>" +
                actionsHtml +
              "</td>" +
            "</tr>";
        }
        container.innerHTML = '<table class="publications-table"><tbody>' + html + "</tbody></table>";
      })
      .catch(function() {
        container.innerHTML = '<p style="color: var(--muted-color);">Failed to load publication list.</p>';
      });
  });
})();
