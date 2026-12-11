var UI = require('ui');
var Vector2 = require('vector2');
var Feature = require('platform/feature');

function createSplash(options) {
  options = options || {};

  var titleText = options.title || 'Currency Exchange';
  var subtitleText = options.subtitle || 'Multi-Currency Converter';
  var iconPath = options.iconPath || 'images/currency32.png';
  var loadingText = options.loadingText || 'Loading...';

  // BW watches: white icon on transparent needs a dark splash, or it vanishes.
  var COLOR_BG = Feature.color('#24B6FF', 'black');
  var COLOR_TEXT = Feature.color('black', 'white');
  var res = Feature.resolution();
  var width = res.x;
  var iconSize = 32;
  var iconX = Math.floor((width - iconSize) / 2);
  var iconY = Math.floor(res.y * 0.19);
  var titleY = iconY + iconSize + 8;
  var subtitleY = titleY + 28;
  var statusY = Math.floor(res.y * 0.83);

  var splash = new UI.Window({
    backgroundColor: COLOR_BG
  });

  var icon = new UI.Image({
    position: new Vector2(iconX, iconY),
    size: new Vector2(iconSize, iconSize),
    image: iconPath,
    compositing: 'set'
  });
  splash.add(icon);

  var title = new UI.Text({
    position: new Vector2(0, titleY),
    size: new Vector2(width, 28),
    text: titleText,
    font: 'GOTHIC_24_BOLD',
    color: COLOR_TEXT,
    textAlign: 'center'
  });
  splash.add(title);

  var subtitle = new UI.Text({
    position: new Vector2(0, subtitleY),
    size: new Vector2(width, 24),
    text: subtitleText,
    font: 'GOTHIC_18',
    color: COLOR_TEXT,
    textAlign: 'center'
  });
  splash.add(subtitle);

  var statusText = new UI.Text({
    position: new Vector2(0, statusY),
    size: new Vector2(width, 24),
    text: loadingText,
    font: 'GOTHIC_14',
    color: COLOR_TEXT,
    textAlign: 'center'
  });
  splash.add(statusText);

  var dots = 0;
  var loadingTimer = setInterval(function () {
    dots = (dots + 1) % 4;
    statusText.text(loadingText + '.'.repeat(dots));
  }, 500);

  splash.on('hide', function () {
    clearInterval(loadingTimer);
  });

  splash.setLoading = function (text) {
    if (typeof text === 'string') {
      loadingText = text;
      statusText.text(text);
    }
  };

  return splash;
}

module.exports = createSplash;
