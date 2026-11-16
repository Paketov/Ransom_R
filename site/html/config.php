<?php

/* ===== Set values below for configure ===== */
/* Font for captcha */
$configData['captcha_font_name'] = 'arial.ttf';

/* Dest bitcoin address */
$configData['dest_wallet'] = "bc1qphqmdpgxk3uwgrwz7jz63qjvzxc7jjdrhekdjt";

/* Minimum amount in USD(dollars) */
$configData['min_amount_usd'] = 300;

/* file for check crypto currency */
$last_cryptocurrency_update_filename = "/var/tmp/last_cryptocurrency_rate.txt";

/* file for lock cryptocurrency update */
$file_for_lock_cryptocurrency_update = "/var/tmp/last_cryptocurrency.lock";

/* sqlite filename for querys */
$sqlite_db_filename = "/var/www/db/local_db.db";

/* ===== End values for configure ===== */

/* return one dollar price */
function get_bitcoin_usd_currency(){
    //https://dev.to/saira_zeeshan_35fc05971fd/how-to-retrieve-bitcoin-prices-from-public-crypto-apis-a-complete-developer-guide-hoj
   
    $api_for_get_currencies = "https://api.coinbase.com/v2/exchange-rates?currency=BTC";
    $default_one_dollar_price = 0.0000154439653;
    
    $responce = file_get_contents($api_for_get_currencies);
    $responce_json = json_decode($responce);
    if(is_null($responce_json)){
        return $default_one_dollar_price; //~1 usd
    } else{
        try{
            return 1.0 / ((double)$responce_json->data->rates->USD);
        } catch(Exception $e){
            return $default_one_dollar_price;//~1 usd
        }
    }
    return $default_one_dollar_price;//~1 usd
}


$lock_fp = fopen($file_for_lock_cryptocurrency_update, "wb+");
/* https://stackoverflow.com/questions/2921469/php-mutual-exclusion-mutex */
/* https://www.php.net/manual/en/function.flock.php */
flock($lock_fp, LOCK_EX);

if (file_exists($last_cryptocurrency_update_filename)) {
    $last_mod_time = filemtime($last_cryptocurrency_update_filename);
    $cur_time = time();
    if(($cur_time - $last_mod_time) > (60 * 60 * 24 * 7)){ /* Update currency every week */
        $configData['min_amount_btc'] = get_bitcoin_usd_currency() * ((double)$configData['min_amount_usd']);
        $output_file = fopen($last_cryptocurrency_update_filename, "w");
        if($output_file){
            fprintf($output_file, "%s", strval($configData['min_amount_btc']));
            fclose($output_file);
        }
    }else{
        $input_file = fopen($last_cryptocurrency_update_filename, "r");
        if($input_file){
            fscanf($input_file, "%s", $configData['min_amount_btc']);
            fclose($input_file);
            $configData['min_amount_btc'] = (double)$configData['min_amount_btc'];
        }
    }
} else {
    $configData['min_amount_btc'] = get_bitcoin_usd_currency() * ((double)$configData['min_amount_usd']);
    $output_file = fopen($last_cryptocurrency_update_filename, "w");
    if($output_file){
        fprintf($output_file, "%s", strval($configData['min_amount_btc']));
        fclose($output_file);
    }
}

/*flock($lock_fp, LOCK_UN);*/
fclose($lock_fp);

/* Minimum amount in BTC */
//$configData['min_amount_btc'] = 0.00463318959;

/* Minimum amount in satoshi */
$configData['min_amount'] = (int)($configData['min_amount_btc'] * 100000000);

?>