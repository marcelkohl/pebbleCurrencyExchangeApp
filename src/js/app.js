var UI = require('ui');
var Feature = require('platform/feature');
var Resource = require('ui/resource');
var createSplash = require('./splash');
var wait = require('./wait');

var curAvailable = ["AUD", "BGN", "BRL", "CAD", "CHF", "CNY", "CZK", "DKK", "EUR", "GBP", "HKD", "HRK", "HUF", "IDR", "ILS", "INR", "ISK", "JPY", "KRW", "MXN", "MYR", "NOK", "NZD", "PHP", "PLN", "RON", "RUB", "SEK", "SGD", "THB", "TRY", "USD", "ZAR"]
var curAvailableDescr = ["Australian Dollar", "Bulgarian Lev", "Brazilian Real", "Canadian Dollar", "Swiss Franc", "Chinese Yuan", "Czech Koruna", "Danish Krone", "Euro", "British Pound", "Hong Kong Dollar", "Croatian Kuna", "Hungarian Forint", "Indonesian Rupiah", "Israeli New Sheqel", "Indian Rupee", "Icelandic Krona", "Japanese Yen", "South Korean Won", "Mexican Peso", "Malaysian Ringgit", "Norwegian Krone", "New Zealand Dollar", "Philippine Peso", "Polish Zloty", "Romanian Leu", "Russian Ruble", "Swedish Krona", "Singapore Dollar", "Thai Baht", "Turkish Lira", "United States Dollar", "South African Rand"];
var gItemToRemove = null;

function currencyIcon(code) {
  var path = 'images/' + code + '.png';
  if (typeof Resource.getId(path) === 'undefined') {
    return null;
  }
  return path;
}

const { requestCurrencies, mode } = require('./currency-api');

var splash = createSplash({
  title: 'Currency Exchange',
  subtitle: 'Multi Currency Converter',
  iconPath: 'images/currency32.png',
  loadingText: 'Loading...'
});

splash.show();

var waitWindow = wait(3000, 'Updating list...');
let waitOnStart = function () {
  waitWindow.show();
}
let waitOnEnd = function () {
  waitWindow.stop();
}

var menuCurrency = new UI.Menu();
var menuListBaseCurr = new UI.Menu();

var removeItem = new UI.Card({
  action: {
    up: 'images/check.png',
    down: 'images/cancel.png'
  },
  title: 'Remove',
  body: 'Remove selected currency?',
  backgroundColor: Feature.color('0xFF0000', 'white')
});

removeItem.on('click', 'down', function(e) {
  removeItem.hide();
});

removeItem.on('click', 'up', function(e) {
  deleteItemCurr();
});

function loadCurrencies(onStart, onUpdate, onEnd){
  onStart()

  var idxToAdd, currSymb, currValue, idxBase;
  var currBase = localStorage.getItem('currBase');

  if (currBase === null){
    localStorage.setItem('currBase', 'USD');
    currBase = localStorage.getItem('currBase');
  }

  let myCurrencies = getMyCurrenciesArray()
  if (myCurrencies.length == 0) {
    myCurrencies.push("USD")
  }

  let currMode = getCurrMode()

  requestCurrencies(
    currBase,
    myCurrencies,
    currMode,
    function (res) {
      var menuItems = [];
      idxBase = curAvailable.indexOf(currBase);
      menuItems.push({
        title: "Base Currency",
        subtitle: idxBase >= 0 ? curAvailableDescr[idxBase] : currBase,
        icon: currencyIcon(currBase)
      });

      for (const [currName, value] of Object.entries(res.data)) {
        idxToAdd = curAvailable.indexOf(currName);
        if (idxToAdd >= 0) {
          currSymb = curAvailable[idxToAdd];
          currValue = (currSymb === currBase ? 1 : value);
          menuItems.push({ title: currSymb + ": " + currValue, subtitle: curAvailableDescr[idxToAdd], icon: currencyIcon(currSymb) });
        }
      }

      menuItems.push({ title: "+", subtitle: "Add New", center: true });

      var sections = { highlightBackgroundColor: Feature.color('0x0055FF', 'black'), sections: [{ items: menuItems }] };
      menuCurrency = new UI.Menu(sections);
      setMenuCurrencyActs();

      menuCurrency.show();
      onEnd()
      removeItem.hide();
      menuListBaseCurr.hide();
    },
    function (error) {
      onUpdate(error)
      setTimeout(function () { loadCurrencies(onStart, onUpdate, onEnd); }, 3000);
    }
  )
}

setTimeout(function() {
  let onStart = function(){splash.setLoading('Requesting data...')}
  let onUpdate = function(d){splash.setLoading('Failed to query currencies')}
  let onEnd = function () {splash.hide();}

  loadCurrencies(onStart, onUpdate, onEnd);
}, 400);

function getCurrMode(){
  var saved = localStorage.getItem('currMode');
  if (saved === mode.PRICE || saved === mode.RATE) {
    return saved;
  }
  return mode.RATE;
}

function modeLabel(currMode){
  return currMode === mode.PRICE ? "Price" : "Rate";
}

function deleteItemCurr(){
  var lMyCurrencies = getMyCurrenciesArray();
  var idxToDel = gItemToRemove.itemIndex - 1;

  lMyCurrencies.splice(idxToDel, 1);

  menuCurrency.hide();
  saveMyCurrenciesArray(lMyCurrencies);
  loadCurrencies(waitOnStart, function(){}, waitOnEnd);
}

function getMyCurrenciesArray(){
  var lMyCurrencies = JSON.parse(localStorage.getItem("myCurrencies"));

  if (lMyCurrencies === null){ lMyCurrencies = []; }

  return lMyCurrencies;
}

function AddToMyCurrenciesArray(pCurrency){
  var lMyCurrencies = getMyCurrenciesArray();
  var isOnMyCurrencies = lMyCurrencies.indexOf(pCurrency);
  var idxToAdd = curAvailable.indexOf(pCurrency);

  if (isOnMyCurrencies >= 0){
    return
  }

  if(idxToAdd >= 0) {
    lMyCurrencies.push(curAvailable[idxToAdd]);
    saveMyCurrenciesArray(lMyCurrencies);
  }
}

function saveMyCurrenciesArray(pCurrArray){
   localStorage.setItem("myCurrencies", JSON.stringify(pCurrArray));
}

var modeWhenBasePickerOpened = null;
var basePickerReloading = false;

function modeMenuItem() {
  return { title: "Mode", subtitle: modeLabel(getCurrMode()), center: true };
}

function toggleCurrMode() {
  var next = getCurrMode() === mode.PRICE ? mode.RATE : mode.PRICE;
  localStorage.setItem('currMode', next);
}

function listCurrencies(pColorMenu, withMode){
  var menuItems = [];

  if (withMode) {
    menuItems.push(modeMenuItem());
  }

  curAvailable.forEach(function(item, index){
    menuItems.push({title:item, subtitle:curAvailableDescr[index], icon: currencyIcon(item)});
  });

  var sections = {highlightBackgroundColor: Feature.color(pColorMenu, 'black'), sections:[{items:menuItems}]};
  menuListBaseCurr = new UI.Menu(sections);
}

function onBasePickerHide() {
  if (basePickerReloading) {
    basePickerReloading = false;
    return;
  }
  if (getCurrMode() === modeWhenBasePickerOpened) {
    return;
  }
  menuCurrency.hide();
  loadCurrencies(waitOnStart, function () { }, waitOnEnd);
}

function listBaseCurrencies(){
  modeWhenBasePickerOpened = getCurrMode();
  listCurrencies('0xFF5500', true);
  menuListBaseCurr.on('select', function(e) {
    if (e.itemIndex === 0) {
      toggleCurrMode();
      menuListBaseCurr.item(0, 0, modeMenuItem());
      return;
    }
    setBaseCurrency(e);
  });
  menuListBaseCurr.on('hide', onBasePickerHide);

  menuListBaseCurr.show();
}

function listAddCurrencies(){
  listCurrencies('0x00AA00');
  menuListBaseCurr.on('select', function(e){ addCurrency(e); });

  menuListBaseCurr.show();
}

function addCurrency(e){
  var idxNewCurr = curAvailable.indexOf(e.item.title);
  if (idxNewCurr >= 0){
    AddToMyCurrenciesArray(e.item.title);

    menuCurrency.hide();
    loadCurrencies(waitOnStart, function () { }, waitOnEnd);
  }
}

function setBaseCurrency(e){
  var idxNewCurr = curAvailable.indexOf(e.item.title);
  if (idxNewCurr >= 0){
    localStorage.setItem('currBase', curAvailable[idxNewCurr]);
    basePickerReloading = true;
    menuListBaseCurr.hide();
    menuCurrency.hide();
    loadCurrencies(waitOnStart, function () { }, waitOnEnd);
  }
}

function setMenuCurrencyActs(){
  menuCurrency.on('select', function(e) {
    if (e.itemIndex === 0) {
      listBaseCurrencies();
    } else if (e.item.title === "+") {
      listAddCurrencies();
    } else {
      gItemToRemove = e;
      removeItem.show();
    }
  });
}
