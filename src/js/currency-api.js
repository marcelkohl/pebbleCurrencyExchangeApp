var ajax = require('ajax');

const baseUrlReq = "https://currency-cache.cerealmx.workers.dev/latest"
const mode = {
  PRICE: "price",
  RATE: "rate",
};

function requestCurrencies(baseCurrency, currencies, requestMode, onSuccess, onError) {
  var urlReq =
    baseUrlReq +
    "?base=" + encodeURIComponent(baseCurrency) +
    "&currencies=" + encodeURIComponent(currencies.join(",")) +
    "&mode=" + encodeURIComponent(requestMode) +
    "&precision=4";

  ajax(
    { url: urlReq, type: "json" },
    function (data) {
      onSuccess(data);
    },
    function () {
      onError();
    }
  );
}

module.exports = { requestCurrencies, mode }
