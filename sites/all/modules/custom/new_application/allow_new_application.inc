<?php


function allow_new_application($form, &$form_state, $id = 0, $type = '') {

// echo 'check'.$online_application_id; die;
    
    $form = array();
    $form['remarks'] = array(
        '#type' => 'textarea',
        '#title' => t('Provide the reason for allowing new application'),
        '#required' => TRUE,
        '#attributes' => array(
            'placeholder' => t('Provide the reason for allowing new application'),
            'class' => array('form-control')
        ),
        '#prefix' => '<div class="col-md-6">',
        '#suffix' => '</div>',
    );

    $form['id'] = array(
        '#type' => 'hidden',
        '#value' => $id,
    );

    $form['info_type'] = array(
        '#type' => 'hidden',
        '#value' => $type,
    );

    $form['actions']['#type'] = 'actions';
    $form['actions']['submit'] = array(
        '#type' => 'submit',
        '#value' => t('Submit'),
        '#attributes' => array('class' => array('btn btn-primary')),
    );
    return $form;
}

function allow_new_application_submit($form, &$form_state){
    global $user;
    $id = isset($form_state['values']['id']) ? decrypt_url($form_state['values']['id']) : 0; 
    $info_type = isset($form_state['values']['info_type']) ? $form_state['values']['info_type'] : '';
    $remarks = isset($form_state['values']['remarks']) ? $form_state['values']['remarks'] : '';

    // if applicant already apply another application then do not allow to apply new application and show message to approver.
    // do not allow status for new-application if the current application is in below statuses
    // 1. applied, 2. ddo_verified_1, 3. housing_sup_approved_1, 4. housingapprover_approved_1, 5. ddo_verified_2, 6. housing_sup_approved_2, 7. housingapprover_approved_2
    // 8. allow_new_application, 9. license_generate, 10. flat_possession_taken, 11. offer_letter_extended, 12. applicant_acceptance

    // $not_allow_arr = array('applied', 'ddo_verified_1', 'housing_sup_approved_1', 'housingapprover_approved_1', 'allotted', 'housing_official_approved', 'ddo_verified_2', 'housing_sup_approved_2', 'housingapprover_approved_2', 'license_generate', 'offer_letter_extended', 'applicant_acceptance');

    $before_allotment_arr = array('applied', 'ddo_verified_1', 'housing_sup_approved_1', 'housingapprover_approved_1');
    $after_allotment_arr = array('allotted', 'housing_official_approved','ddo_verified_2', 'housing_sup_approved_2', 'housingapprover_approved_2', 'license_generate', 'offer_letter_extended', 'applicant_acceptance','license_extended');

    /**************** it is done from approver end ************/

    if($info_type == 'hrms'){
        $applicant_hrms_id = $id;

        // get all applications of this applicant from online application table and check if any application is in not allow status
        $query = db_select('housing_online_application', 'hoa');
        $query->innerJoin('housing_applicant_official_detail', 'haod', 'haod.applicant_official_detail_id = hoa.applicant_official_detail_id');
        $query->fields('hoa', ['online_application_id','status']);
        $query->fields('haod', ['uid','hrms_id']);
        $query->condition('haod.hrms_id', $applicant_hrms_id, '=');  
        $result = $query->execute();
        $all_applications = $result->fetchAll();

    }else{
        
        // get applicant user id or hrms id from online application table and official detail table from online application id only
        $query = db_select('housing_online_application', 'hoa');
        $query->innerJoin('housing_applicant_official_detail', 'haod', 'haod.applicant_official_detail_id = hoa.applicant_official_detail_id');
        $query->fields('hoa', ['online_application_id','status']);
        $query->fields('haod', ['uid','hrms_id']);
        $query->condition('hoa.online_application_id', $id, '=');
        $result = $query->execute();
        $single_applications = $result->fetchObject();

        

        if(!empty($single_applications)){
            $applicant_uid = $single_applications->uid;
            $applicant_hrms_id = $single_applications->hrms_id;

            // get all applications of this applicant from online application table
            $query2 = db_select('housing_online_application', 'hoa');
            $query2->innerJoin('housing_applicant_official_detail', 'haod', 'haod.applicant_official_detail_id = hoa.applicant_official_detail_id');
            $query2->fields('hoa', ['online_application_id','status']);
            $query2->fields('haod', ['uid','hrms_id']);
            $db_or = db_or();
            $db_or->condition('haod.uid', $applicant_uid, '=');
            $db_or->condition('haod.hrms_id', $applicant_hrms_id, '=');
            $query2->condition($db_or);
            $result2 = $query2->execute();
            $all_applications = $result2->fetchAll();

        }
    }

    $online_application_array = $eo_application_array = $notallow_application_array = array();
    if(!empty($all_applications)){
        foreach($all_applications as $application){
            // process each application
            if(in_array($application->status, $before_allotment_arr)){
                $online_application_array[] = $application->online_application_id;
            }else if($application->status == 'existing_occupant'){
                $eo_application_array[] = $application->online_application_id;
            }else if(in_array($application->status, $after_allotment_arr)){
                $notallow_application_array[] = $application->online_application_id;
            }
        }
        if(count($eo_application_array) > 0 && (count($online_application_array) > 0) && (count($notallow_application_array) == 0)){
            // echo 'eo application untouched, rest application gulor allow_new_application flag hobe 1'.'<br>' ;
            $query = db_update('housing_online_application')
            ->fields(array(
                'allow_new_application' => 1, 
                'date_of_verified' => date('Y-m-d H:i:s'),
                'remarks' => $remarks,
            ))
            ->condition('online_application_id', $online_application_array, 'IN');
            $query->execute();

            // insert log data for all applications which are updated to allow_new_application = 1
            foreach($online_application_array as $online_application_id){
                // get info from online application table and official detail table for log entry
                $query3 = db_select('housing_online_application', 'hoa');
                $query3->innerJoin('housing_applicant_official_detail', 'haod', 'haod.applicant_official_detail_id = hoa.applicant_official_detail_id');
                $query3->fields('hoa', ['online_application_id','status', 'application_no', 'computer_serial_no', 'physical_application_no']);
                $query3->fields('haod', ['uid','hrms_id']);
                $query3->condition('hoa.online_application_id', $online_application_id, '=');   
                $result3 = $query3->execute();
                $application_data = $result3->fetchObject();

                db_insert('housing_allow_new_application_log')
                ->fields(array(
                    'hrms_id' => $application_data->hrms_id,
                    'application_no' => $application_data->application_no,
                    'computer_serial_no' => $application_data->computer_serial_no,
                    'physical_application_no' => $application_data->physical_application_no,
                    'status' => $application_data->status, // last status before allowing new application
                    'online_application_id' => $online_application_id,
                    'remarks' => $remarks,
                    'done_by_uid' => $user->uid, // who is allowing the new application
                    'created_at' => date('Y-m-d H:i:s'),
                ))
                ->execute();
            }
            drupal_set_message(t('New application allowed successfully.'));

        }else if(count($eo_application_array) > 0 && (count($online_application_array) == 0) && (count($notallow_application_array) == 0)){
            echo 'eo application er flag update hobe 1'.'<br>' ; 
            $query = db_update('housing_online_application')
            ->fields(array(
                'allow_new_application' => 1, 
                'date_of_verified' => date('Y-m-d H:i:s'),
                'remarks' => $remarks,
            ))
            ->condition('online_application_id', $eo_application_array, 'IN');
            $query->execute();

            // insert log data for all applications which are updated to allow_new_application = 1
            foreach($eo_application_array as $online_application_id){
                // get info from online application table and official detail table for log entry
                $query3 = db_select('housing_online_application', 'hoa');
                $query3->innerJoin('housing_applicant_official_detail', 'haod', 'haod.applicant_official_detail_id = hoa.applicant_official_detail_id');
                $query3->fields('hoa', ['online_application_id','status', 'application_no', 'computer_serial_no', 'physical_application_no']);
                $query3->fields('haod', ['uid','hrms_id']);
                $query3->condition('hoa.online_application_id', $online_application_id, '=');   
                $result3 = $query3->execute();
                $application_data = $result3->fetchObject();

                db_insert('housing_allow_new_application_log')
                ->fields(array(
                    'hrms_id' => $application_data->hrms_id,
                    'application_no' => $application_data->application_no,
                    'computer_serial_no' => $application_data->computer_serial_no,
                    'physical_application_no' => $application_data->physical_application_no,
                    'status' => $application_data->status, // last status before allowing new application
                    'online_application_id' => $online_application_id,
                    'remarks' => $remarks,
                    'done_by_uid' => $user->uid, // who is allowing the new application
                    'created_at' => date('Y-m-d H:i:s'),
                ))
                ->execute();
            }
            drupal_set_message(t('New application allowed successfully.'));
            drupal_goto('existing-occupant-list');
        }else if(count($notallow_application_array) > 0){
            drupal_set_message(t('This applicant already has an application in process. New application cannot be allowed at this time.'), 'error');
        }else{
            drupal_set_message(t('There is some error!'), 'error');
        }
    }
}