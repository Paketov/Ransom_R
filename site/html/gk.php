<?php
/*
 * gk - Get Key
 *
 *  https://github.com/denpamusic/php-bitcoinrpc
 *  https://developer.bitcoin.org/reference/rpc/gettransaction.html
 *  https://bitcoin.org/en/full-node#firewall-configuration
 *  https://bitcoin.stackexchange.com/questions/44373/how-would-one-monitor-an-address-for-a-transaction-and-1-confirmation-in-php
 *  https://en.bitcoin.it/wiki/API_reference_%28JSON-RPC%29
 *  https://bitcoin.stackexchange.com/questions/51794/how-to-get-the-list-of-transactions-of-input-outputs-for-a-bitcoin-address-in-js
 *  https://live.blockcypher.com/btc/ - transactions info
 *
 * Bitcoin json api
 * https://www.blockchain.com/explorer/api/blockchain_api
 *
 * Bitcoin Blockchain Info
 * https://blockchain.info/rawtx/33d99b4000ab95b08f5176ef33b1ae1b8e840c0ef8833f31bb1f6689c0019db3 - for example
 * https://live.blockcypher.com/btc/tx/33d99b4000ab95b08f5176ef33b1ae1b8e840c0ef8833f31bb1f6689c0019db3/ - for example
 *
 *
 * SQLite3
 *  https://zetcode.com/php/sqlite3/
 *
 *    sudo apt-get install sqlite3
 *    sudo mkdir /var/www/db
 *    sudo chmod 666 /var/www/db
 *    sudo chown user.users /var/www/db
 *    cd /var/www/db
 *    sqlite3 local_db.db
 *    CREATE TABLE DefaultTable(Id INTEGER PRIMARY KEY, QueryCode TEXT, TransactionId TEXT, DestWallet TEXT, Paid INTEGER);
 *    .exit
 *    sudo chmod 666 /var/www/db/local_db.db
 *
 *
 *
 *
 * About run wine
 * https://stackoverflow.com/questions/2883925/how-to-execute-a-exe-program-by-php-script
 *
 * About install wine
 * https://phoenixnap.com/kb/how-to-install-wine-on-ubuntu
 *
 *
 * This is cool help about wine!!!
 * https://stackoverflow.com/questions/1377388/how-to-use-wine-from-apache-php-var-www-is-not-owned-by-you
 * by query as https://www.google.com/search?q=php+run+wine
 *
 *   sudo cp -R ~/.wine /var/www
 *   sudo chown -R www-data.www-data /var/www/.wine
 *
 *
 *
 * */
include_once "config.php";

session_start();

main();


function main(){
    global $configData;

    $bitcoin_transaction_api_addr = "https://blockchain.info/rawtx/";

    $dest_wallet = $configData['dest_wallet'];
    $min_amount = $configData['min_amount'];
    $min_amount_btc = $configData['min_amount_btc'];

    $QueryCode = $_GET["qc"];
    $TransactID = $_GET["ti"];
    $CaptchaText = $_GET["ca"];

    if(is_null($QueryCode) || (preg_match("/^[a-zA-Z0-9_-]+$/", $QueryCode) == 0)){
        echo(json_encode( ["status" => "error", "description" => "Invalid Query Code"]));
        return;
    }

    if(is_null($TransactID) || (preg_match("/^[a-zA-Z0-9_-]+$/", $TransactID) == 0)){
        //https://developer.bitcoin.org/reference/transactions.html
        //base58 is used https://github.com/bitcoin/bitcoin/blob/master/src/base58.cpp
        echo(json_encode( ["status" => "error", "description" => "Invalid Transact ID"]));
        return;
    }

    if(is_null($_SESSION['captcha']) || ($_SESSION['captcha'] != $CaptchaText)){
        echo(json_encode( ["status" => "error", "description" => "Invalid captcha"]));
        return;
    }

    $_SESSION['captcha'] = null;

    //Check in DB

    $db = new SQLite3($sqlite_db_filename);

    $db->query("CREATE TABLE IF NOT EXISTS DefaultTable(Id INTEGER PRIMARY KEY, QueryCode TEXT, TransactionId TEXT, DestWallet TEXT, Paid INTEGER);");

    $QueryResult =  $db->query("SELECT * FROM DefaultTable WHERE DefaultTable.TransactionId = '{$TransactID}'");

    $PaidInOneTransaction = 0;
    if(!is_null($QueryResult)){
        while($row = $QueryResult->fetchArray()){
            if($row['QueryCode'] == $QueryCode){
                $DecryptorRes = ExecDecryptor($QueryCode);
                if(is_null($DecryptorRes)){
                    echo(json_encode( ["status" => "error", "description" => "Internal decrypt error. Maybe invalid query code"]));
                    return;
                }
                echo(json_encode( ["status" => "OK", "result" => $DecryptorRes]));
                return;
            }
            if($row['DestWallet'] == $dest_wallet)
                $PaidInOneTransaction += (int)$row['Paid'];
        }
    }

    //Load info about transaction from blockchain.info
    $transaction_string_json = file_get_contents($bitcoin_transaction_api_addr . $TransactID);

    $transaction_json = json_decode($transaction_string_json);

    if(is_null($transaction_json)){
        echo(json_encode( ["status" => "error", "description" => "Not get info about transaction"]));
        return;
    }

    $transfered_amount = 0;
    $is_in_transaction_have_dest_wallet = false;
    try{
        for($i = 0; $i < count($transaction_json->out); $i++){
            try{
                if(strcmp($transaction_json->out[$i]->addr, $dest_wallet) == 0){
                    $is_in_transaction_have_dest_wallet = true;
                    $transfered_amount += (int)$transaction_json->out[$i]->value;
                }
            }catch(Exception $e){}
        }

        for($i = 0; $i < count($transaction_json->inputs); $i++){
            try{
                if(strcmp($transaction_json->inputs[$i]->prev_out->addr, $dest_wallet) == 0){
                    $transfered_amount -= (int)$transaction_json->inputs[$i]->prev_out->value;
                    if($transfered_amount < 0)
                        $transfered_amount = 0;
                }
            }catch(Exception $e){}
        }
    }catch(Exception $e){}

    if(!$is_in_transaction_have_dest_wallet){
        echo(json_encode( ["status" => "error", "description" => "In this transaction not have dest wallet adress ({$dest_wallet})"]));
        return;
    }

    if($transfered_amount < $min_amount){
        echo(json_encode( ["status" => "error", "description" => "Amount small, send greather then ". $min_amount_btc . " BTC amount"]));
        return;
    }

    if(($PaidInOneTransaction + $min_amount) > $transfered_amount){
        echo(json_encode( ["status" => "error", "description" => "In this transaction({$TransactID}) not have money, use another transaction"]));
        return;
    }

    $SqlExec = "INSERT INTO DefaultTable(QueryCode, TransactionId, DestWallet, Paid) VALUES('{$QueryCode}', '{$TransactID}', '{$dest_wallet}', {$min_amount})";
    $db->exec($SqlExec);

    $DecryptorRes = ExecDecryptor($QueryCode);
    if(is_null($DecryptorRes)){
        echo(json_encode( ["status" => "error", "description" => "Internal decrypt error. Maybe invalid query code"]));
        return;
    }
    echo(json_encode( ["status" => "OK", "result" => $DecryptorRes]));
    return;
}

function ExecDecryptor($QueryCode) {
    //https://stackoverflow.com/questions/1377388/how-to-use-wine-from-apache-php-var-www-is-not-owned-by-you

    $ExecOutput = [];
    $ExecReturn = 1;
    exec("wine C:\\\\r_decrypt_key.exe -d {$QueryCode} C:\\\\r", $ExecOutput, $ExecReturn);

    if($ExecReturn == 0)
        return $ExecOutput[0];
    return null;
}


?>